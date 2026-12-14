#pragma once
#include <algorithm>
#include <cmath>
#include <ctime>
#include <string>
#include <tuple>
#include <vector>

// ABI mirror from weatherforecast upstream 2976a4b99fef8f577127f08e82e05dde1383917f,
// optional config read from 45a41f86045787a93ec5cb0786c3439f82ce5ca7.
// No link dependency on the optional plugin.
struct cServiceWeatherPointV1 {
    std::time_t timeStamp = 0;            // Unix time in seconds
    float temperature = 0;                // degrees Celsius
    float apparentTemperature = 0;        // degrees Celsius
    float minTemperature = 0;             // degrees Celsius
    float maxTemperature = 0;             // degrees Celsius
    std::string summary;
    std::string icon;                     // existing forecast.io-compatible icon name
    float precipitationAmount = 0;        // mm per source period
    float precipitationProbability = 0;   // 0..1
    std::string precipitationType;
    float humidity = 0;                   // 0..1
    float windSpeed = 0;                  // km/h
    int windBearing = 0;                  // degrees
    float visibility = 0;                 // km
    float cloudCover = 0;                 // 0..1
    float pressure = 0;                   // hPa
    std::time_t sunrise = 0;              // Unix time, only current weather and today, else 0
    std::time_t sunset = 0;               // Unix time, only current weather and today, else 0
};

struct cServiceWeatherForecastV1 {
    bool hasCurrent = false;
    bool currentIsForecast = false;              // true if a forecast step substitutes for current weather
    cServiceWeatherPointV1 current;
    std::vector<cServiceWeatherPointV1> hourly;  // up to 16 three-hour steps
    std::vector<cServiceWeatherPointV1> daily;   // available day summaries, including today
};

// Service ID: "Weatherforecast-GetConfig-v1.0"
// Read-only configuration, never contains the stored API key.
struct cServiceWeatherConfigV1 {
    std::string city;
    float latitude = 0;
    float longitude = 0;
    int updateInterval = 30; // minutes
    bool apiKeyConfigured = false;
    bool refreshPending = false;
};

namespace suiteosd {
struct WeatherHome {
    bool available=false,stale=false,configAvailable=false;
    cServiceWeatherForecastV1 forecast;
    cServiceWeatherConfigV1 config;
    int days() const {return int(std::min<size_t>(5,forecast.daily.size()));}
    bool visible() const {return available&&(forecast.hasCurrent||days()>0);}
};
template<class Caller> WeatherHome ReadWeatherHome(Caller call){
    WeatherHome w;
    cServiceWeatherConfigV1 before;
    w.configAvailable=call("Weatherforecast-GetConfig-v1.0",&before);
    w.available=call("Weatherforecast-GetForecast-v1.0",&w.forecast);
    if(!w.available)return {};
    if(w.configAvailable){
        if(!call("Weatherforecast-GetConfig-v1.0",&w.config)||
           std::tie(before.city,before.latitude,before.longitude,before.refreshPending)!=
           std::tie(w.config.city,w.config.latitude,w.config.longitude,w.config.refreshPending))
            return {};
    }
    if(w.forecast.daily.size()>5)w.forecast.daily.resize(5);
    if(w.forecast.hourly.size()>16)w.forecast.hourly.resize(16);
    return w;
}
inline auto WeatherPointFields(const cServiceWeatherPointV1 &p){
    return std::tie(p.timeStamp,p.temperature,p.apparentTemperature,p.minTemperature,p.maxTemperature,
        p.summary,p.icon,p.precipitationAmount,p.precipitationProbability,p.precipitationType,
        p.humidity,p.windSpeed,p.windBearing,p.visibility,p.cloudCover,p.pressure,p.sunrise,p.sunset);
}
inline bool SameWeather(const WeatherHome &a,const WeatherHome &b){
    if(std::tie(a.available,a.stale,a.configAvailable,a.config.city,a.config.latitude,a.config.longitude,a.config.refreshPending,
        a.forecast.hasCurrent,a.forecast.currentIsForecast)!=
       std::tie(b.available,b.stale,b.configAvailable,b.config.city,b.config.latitude,b.config.longitude,b.config.refreshPending,
        b.forecast.hasCurrent,b.forecast.currentIsForecast))return false;
    if(a.forecast.hasCurrent&&WeatherPointFields(a.forecast.current)!=WeatherPointFields(b.forecast.current))return false;
    auto same=[](const auto &x,const auto &y){return x.size()==y.size()&&std::equal(x.begin(),x.end(),y.begin(),
        [](const auto &p,const auto &q){return WeatherPointFields(p)==WeatherPointFields(q);});};
    return same(a.forecast.daily,b.forecast.daily)&&same(a.forecast.hourly,b.forecast.hourly);
}
inline bool AcceptWeather(WeatherHome &old,WeatherHome next){
    if(!next.available&&old.visible()){next=old;next.stale=true;}
    if(SameWeather(old,next))return false;
    old=std::move(next);return true;
}
inline std::string WeatherDegrees(float v){return std::isfinite(v)?std::to_string(int(std::round(v)))+"°":"–";}
inline std::string WeatherMetric(float v,const char *unit){return std::isfinite(v)?std::to_string(int(std::round(v)))+" "+unit:"–";}
inline std::string WeatherTime(std::time_t value,const char *format){
    std::tm t{};char text[64]{};
    return value>0&&localtime_r(&value,&t)&&std::strftime(text,sizeof(text),format,&t)?text:"–";
}
enum class WeatherIcon { Sun, Moon, Cloud, Partly, Rain, Snow, Storm, Fog };
inline WeatherIcon WeatherGlyph(const std::string &id){
    if(id=="clear-day"||id=="01d")return WeatherIcon::Sun;
    if(id=="clear-night"||id=="01n")return WeatherIcon::Moon;
    if(id.find("partly")!=std::string::npos||id.rfind("02",0)==0)return WeatherIcon::Partly;
    if(id.find("thunder")!=std::string::npos||id.rfind("11",0)==0)return WeatherIcon::Storm;
    if(id.find("snow")!=std::string::npos||id.find("sleet")!=std::string::npos||id.rfind("13",0)==0)return WeatherIcon::Snow;
    if(id.find("rain")!=std::string::npos||id.rfind("09",0)==0||id.rfind("10",0)==0)return WeatherIcon::Rain;
    if(id.find("fog")!=std::string::npos||id.rfind("50",0)==0)return WeatherIcon::Fog;
    return WeatherIcon::Cloud;
}
// Scalable native rectangle glyph, no font emoji or external artwork dependency.
template<class Rect> void DrawWeatherGlyph(WeatherIcon icon,Rect rect){
    auto box=[&](int x,int y,int w,int h,bool accent=false){rect(x,y,w,h,accent);};
    auto sun=[&](int x,int y){box(x+4,y,2,2,true);box(x+4,y+8,2,2,true);box(x,y+4,2,2,true);box(x+8,y+4,2,2,true);box(x+3,y+3,4,4,true);};
    auto cloud=[&](int x,int y){box(x+3,y,6,3);box(x+1,y+3,13,4);box(x+3,y+7,10,2);};
    if(icon==WeatherIcon::Sun){sun(3,3);return;}
    if(icon==WeatherIcon::Moon){box(5,2,3,12,true);box(8,10,5,4,true);return;}
    if(icon==WeatherIcon::Partly){sun(1,0);cloud(1,6);return;}
    cloud(0,2);
    if(icon==WeatherIcon::Rain||icon==WeatherIcon::Storm){box(3,12,2,3,true);box(8,12,2,3,true);box(12,12,2,3,true);}
    if(icon==WeatherIcon::Snow){box(4,12,2,2);box(10,14,2,2);}
    if(icon==WeatherIcon::Fog){box(2,12,12,1);box(4,15,12,1);}
}
}
