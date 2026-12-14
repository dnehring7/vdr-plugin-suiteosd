#include "../weather_home.h"
#include <cassert>
#include <cstring>
int main(){
    using namespace suiteosd;
    auto call=[](const char *id,void *data){
        if(std::strcmp(id,"Weatherforecast-GetConfig-v1.0")==0)return false;
        auto &f=*static_cast<cServiceWeatherForecastV1*>(data);
        f.hasCurrent=true;f.current.temperature=7;f.daily.resize(7);f.hourly.resize(20);return true;
    };
    auto w=ReadWeatherHome(call);assert(w.visible()&&w.days()==5&&w.forecast.hourly.size()==16&&!w.configAvailable);
    assert(!AcceptWeather(w,ReadWeatherHome(call)));
    assert(AcceptWeather(w,{}));assert(w.stale&&w.visible());
    assert(!AcceptWeather(w,{}));assert(AcceptWeather(w,ReadWeatherHome(call))&&!w.stale);
    int reads=0;
    auto inconsistent=[&](const char *id,void *data){
        if(std::strcmp(id,"Weatherforecast-GetConfig-v1.0")==0){
            static_cast<cServiceWeatherConfigV1*>(data)->city=++reads==1?"Hamburg":"Berlin";return true;
        }return call(id,data);
    };
    assert(!ReadWeatherHome(inconsistent).available);
    assert(WeatherDegrees(-3.2f)=="-3°");
    assert(WeatherGlyph("partly-cloudy-day")==WeatherIcon::Partly);
    int rects=0;DrawWeatherGlyph(WeatherIcon::Rain,[&](int,int,int,int,bool){++rects;});assert(rects>3);
}
