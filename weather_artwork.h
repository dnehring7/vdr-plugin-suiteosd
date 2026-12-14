// Original SuiteOSD weather vector artwork, distributed under the project license.
// Embedded source: no downloaded assets, font emoji, file access or new dependencies.
// Rasterize only on the existing weather worker, then reuse opaque ARGB at display size.
#pragma once
#include "weather_home.h"
#include "artwork_decode.h"
#include "web_palette.h"
#include <array>

namespace suiteosd {
inline std::string WeatherSvg(WeatherIcon icon) {
    constexpr auto defs=R"SVG(<svg xmlns="http://www.w3.org/2000/svg" width="128" height="128" viewBox="0 0 128 128">
<defs>
<linearGradient id="cloud" x1="0" y1="0" x2="0.22" y2="1"><stop stop-color="#f8fcff"/><stop offset=".46" stop-color="#c5dbf5"/><stop offset="1" stop-color="#779acb"/></linearGradient>
<linearGradient id="front" x1="0" y1="0" x2="0.15" y2="1"><stop stop-color="#eaf4ff"/><stop offset="1" stop-color="#91b3df"/></linearGradient>
<linearGradient id="sun" x1="0" y1="0" x2="0.35" y2="1"><stop stop-color="#fff5a8"/><stop offset=".45" stop-color="#ffcf39"/><stop offset="1" stop-color="#f69813"/></linearGradient>
<linearGradient id="water" x1="0" y1="0" x2="0.4" y2="1"><stop stop-color="#96f3ff"/><stop offset="1" stop-color="#16a8f4"/></linearGradient>
<linearGradient id="moon" x1="0" y1="0" x2="0.4" y2="1"><stop stop-color="#fff5cf"/><stop offset="1" stop-color="#a7bce6"/></linearGradient>
<g id="sunShape"><g stroke="#ffda54" stroke-width="5" stroke-linecap="round"><path d="M64 9v9 M64 110v9 M9 64h9 M110 64h9 M25 25l7 7 M96 96l7 7 M25 103l7-7 M96 32l7-7"/></g><circle cx="64" cy="64" r="36" fill="url(#sun)" stroke="#ffde78" stroke-width="1.5"/><ellipse cx="53" cy="44" rx="18" ry="8" fill="#fff8d5" opacity=".22" transform="rotate(-24 53 44)"/></g>
<g id="moonShape"><path d="M78 11C40 4 14 30 14 63c0 31 25 53 54 53 23 0 42-13 51-32C86 94 52 72 52 42c0-12 8-24 26-31Z" fill="url(#moon)"/><g fill="#e2efff"><path d="M101 12l3 8 8 3-8 3-3 8-3-8-8-3 8-3Z"/><circle cx="115" cy="47" r="3"/></g></g>
<g id="cloudShape"><path d="M32 89C17 89 9 80 9 67c0-14 11-25 25-25 4-18 17-28 34-28 20 0 32 13 35 32 12 3 19 11 19 22 0 13-9 21-23 21Z" fill="url(#cloud)" stroke="#e0edff" stroke-opacity=".45" stroke-width="1.1"/><path d="M29 88C16 88 10 80 10 70c0-12 9-21 21-21 5-12 16-18 27-16 10 1 17 8 21 18 5-4 12-5 18-3 12 3 18 10 18 21 0 12-9 19-21 19Z" fill="url(#front)"/></g>
<g id="rainShape" stroke="url(#water)" stroke-width="6" stroke-linecap="round"><path d="M35 88l-9 16 M60 91l-9 16 M85 88l-9 16 M108 89l-8 14"/><path d="M47 111l-5 9 M96 111l-5 9" opacity=".8"/></g>
<g id="snowShape" stroke="#e8f5ff" stroke-width="2.7" stroke-linecap="round"><path d="M32 88v22 M22 93l20 12 M22 105l20-12 M66 99v22 M56 104l20 12 M56 116l20-12 M100 88v22 M90 93l20 12 M90 105l20-12"/></g>
</defs>)SVG";
    std::string s=defs;
    switch(icon){
    case WeatherIcon::Sun:s+=R"SVG(<use href="#sunShape" xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#sunShape"/>)SVG";break;
    case WeatherIcon::Moon:s+=R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#moonShape"/>)SVG";break;
    case WeatherIcon::Partly:
    case WeatherIcon::PartlyNight:
        s+=icon==WeatherIcon::Partly?R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#sunShape" transform="translate(38 0) scale(.71)"/>)SVG":R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#moonShape" transform="translate(43 1) scale(.65)"/>)SVG";
        s+=R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#cloudShape" transform="translate(0 26) scale(.96)"/>)SVG";break;
    case WeatherIcon::Rain:
    case WeatherIcon::Snow:
    case WeatherIcon::Sleet:
    case WeatherIcon::Storm:
        s+=R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#cloudShape" transform="translate(7 0) scale(.90)"/>)SVG";
        if(icon==WeatherIcon::Rain||icon==WeatherIcon::Sleet)s+=R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#rainShape"/>)SVG";
        if(icon==WeatherIcon::Snow)s+=R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#snowShape"/>)SVG";
        if(icon==WeatherIcon::Sleet)s+=R"SVG(<path d="M65 98v22 M55 103l20 12 M55 115l20-12" stroke="#e8f5ff" stroke-width="3" stroke-linecap="round"/>)SVG";
        if(icon==WeatherIcon::Storm)s+=R"SVG(<path d="M70 73 47 103h20l-8 24 33-38H72l9-16Z" fill="url(#sun)" stroke="#ffe17b" stroke-width="1.5"/><path d="M28 89l-8 15 M105 88l-8 15" stroke="#39c6ff" stroke-width="5" stroke-linecap="round"/>)SVG";
        break;
    case WeatherIcon::Fog:
        s+=R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#cloudShape" transform="translate(9 -1) scale(.85)"/><g stroke="#a9c7e6" stroke-width="5" stroke-linecap="round"><path d="M18 86h90 M29 100h86 M17 114h75"/></g>)SVG";break;
    case WeatherIcon::Wind:
        s+=R"SVG(<g fill="none" stroke="#bce6fa" stroke-width="6" stroke-linecap="round"><path d="M10 44h70c23 0 23-25 8-25-10 0-13 5-14 10 M8 64h97c17 0 17 21 2 21 M17 86h45c21 0 22 24 5 24-8 0-12-5-13-10"/></g>)SVG";break;
    case WeatherIcon::Drop:
        s+=R"SVG(<path d="M64 9C54 33 23 59 23 82a41 41 0 0 0 82 0C105 59 74 33 64 9Z" fill="url(#water)" stroke="#b4f1ff" stroke-width="2"/><path d="M39 72c-6 15 0 26 9 29" stroke="#d3fbff" stroke-opacity=".75" stroke-width="5" stroke-linecap="round" fill="none"/>)SVG";break;
    default:s+=R"SVG(<use xmlns:xlink="http://www.w3.org/1999/xlink" xlink:href="#cloudShape" transform="translate(0 19)"/>)SVG";break;
    }
    return s+"</svg>";
}

enum class WeatherArtSlot { Sidebar, SidebarFocus, Rail, DetailHero, DetailSmall, Drop, Count };
struct WeatherArtworkSet {
    int width=0,height=0;
    static constexpr int icons=int(WeatherIcon::Count), slots=int(WeatherArtSlot::Count);
    std::array<std::array<Artwork,icons>,slots> pixels;
    bool matches(int w,int h)const{return w>0&&h>0&&w==width&&h==height;}
    const Artwork &get(WeatherArtSlot slot,WeatherIcon icon)const{return pixels[int(slot)][int(icon)];}
    std::size_t bytes()const{
        std::size_t sum=0;for(const auto &row:pixels)for(const auto &a:row)sum+=a.argb.capacity()*sizeof(uint32_t);return sum;
    }
};
inline WeatherArtworkSet PrepareWeatherArtwork(int w,int h){
    WeatherArtworkSet set; if(w<=0||h<=0)return set;
    set.width=w;set.height=h;
    constexpr std::array<int,WeatherArtworkSet::slots> sizes{{30,30,112,104,54,23}};
    constexpr std::array<uint32_t,WeatherArtworkSet::slots> mattes{{webSurface,webCardAlt,webCard,webBackground,webCard,webCard}};
    for(int i=0;i<WeatherArtworkSet::icons;++i){
        const auto icon=WeatherIcon(i);const auto svg=WeatherSvg(icon);
        for(int j=0;j<WeatherArtworkSet::slots;++j){
            if((icon==WeatherIcon::Drop)!=(j==int(WeatherArtSlot::Drop)))continue;
            const int size=std::clamp(std::min(sizes[j]*w/1600,sizes[j]*h/900),1,256);
            auto &a=set.pixels[j][i];
            a=RenderLocalSvg(svg,size,size);
            if(a.valid())OpaqueArtwork(a,mattes[j]);
        }
    }
    return set;
}
}
