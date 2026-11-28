#include "ModText.h"
#include "../third_party/nlohmann/json.hpp"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <map>
#include <stdexcept>
#include <string_view>
#include <utility>
#include <vector>

namespace LawnModText
{
namespace
{
using Json=nlohmann::json;
using Strings=std::map<std::string,std::string,std::less<>>;
struct State
{
    std::filesystem::path root;
    Strings russian,english,bindings;
    std::string locale="ru",error,diagnostic;
} state;

Json Read(const std::filesystem::path& path)
{
    std::ifstream input(path);
    if(!input)throw std::runtime_error("cannot open "+path.string());
    return Json::parse(input);
}

Strings ReadStrings(const Json& document,const char* locale)
{
    if(document.at("schema")!=1||document.at("locale")!=locale||!document.at("strings").is_object())
        throw std::runtime_error("invalid mod text dictionary schema/locale");
    Strings result;
    for(auto row=document.at("strings").begin();row!=document.at("strings").end();++row)
    {
        if(row.key().empty()||!row.value().is_string()||row.value().get_ref<const std::string&>().empty())
            throw std::runtime_error("empty/invalid mod text key or value: "+row.key());
        result.emplace(row.key(),row.value().get<std::string>());
    }
    if(result.empty())throw std::runtime_error("empty mod text dictionary");
    return result;
}

struct Placeholders
{
    std::vector<std::string> printfArguments;
    std::map<std::string,int> named;
    int escapedPercent=0;
    bool operator==(const Placeholders&) const=default;
};

Placeholders Signature(const std::string& text)
{
    Placeholders result;
    for(size_t i=0;i<text.size();++i)
    {
        if(text[i]=='{'&&i+1<text.size())
        {
            const auto end=text.find('}',i+1);
            if(end!=std::string::npos)
            {
                const auto name=text.substr(i+1,end-i-1);
                if(!name.empty()&&std::all_of(name.begin(),name.end(),[](unsigned char c){return std::isalnum(c)||c=='_';}))
                    ++result.named[name];
            }
        }
        if(text[i]!='%')continue;
        size_t end=i+1;if(end==text.size())continue;
        if(text[end]=='%'){++result.escapedPercent;++i;continue;}
        while(end<text.size()&&std::string_view("-+#0").find(text[end])!=std::string_view::npos)++end;
        int stars=0;
        if(end<text.size()&&text[end]=='*'){++stars;++end;}
        else while(end<text.size()&&std::isdigit(static_cast<unsigned char>(text[end])))++end;
        if(end<text.size()&&text[end]=='.')
        {
            ++end;
            if(end<text.size()&&text[end]=='*'){++stars;++end;}
            else while(end<text.size()&&std::isdigit(static_cast<unsigned char>(text[end])))++end;
        }
        std::string length;
        if(text.compare(end,3,"I64")==0||text.compare(end,3,"I32")==0){length=text.substr(end,3);end+=3;}
        else if(text.compare(end,2,"ll")==0||text.compare(end,2,"hh")==0){length=text.substr(end,2);end+=2;}
        else if(end<text.size()&&std::string_view("hljztLw").find(text[end])!=std::string_view::npos)length=text.substr(end++,1);
        if(end==text.size()||std::string_view("diuoxXfFeEgGaAcCsSpn").find(text[end])==std::string_view::npos)continue;
        while(stars-->0)result.printfArguments.push_back("width-int");
        result.printfArguments.push_back(length+text[end]);i=end;
    }
    return result;
}
}

bool Initialize(const std::filesystem::path& installRoot,std::string& error)
{
    State next;next.root=installRoot;
    try
    {
        const auto russian=Read(installRoot/"locales"/"ru"/"mod.json");
        next.russian=ReadStrings(russian,"ru");
        const auto& bindings=russian.at("bindings");
        if(!bindings.is_object())throw std::runtime_error("invalid explicit UI literal bindings");
        for(auto row=bindings.begin();row!=bindings.end();++row)
        {
            if(!row.value().is_string()||!next.russian.contains(row.value().get_ref<const std::string&>()))
                throw std::runtime_error("mod text binding points to an absent key: "+row.key());
            next.bindings.emplace(row.key(),row.value().get<std::string>());
        }
        const auto activePath=installRoot/"languages"/"active.json";
        if(std::filesystem::exists(activePath))
        {
            const auto active=Read(activePath);
            const auto locale=active.at("locale").get<std::string>();
            if(locale!="ru"&&locale!="en")throw std::runtime_error("unsupported local UI locale");
            next.locale=locale;
        }
        if(next.locale=="en")
        {
            try
            {
                next.english=ReadStrings(Read(installRoot/"languages"/"en"/"mod.en.json"),"en");
                for(const auto& [key,russianText]:next.russian)
                {
                    const auto translated=next.english.find(key);
                    if(translated==next.english.end())throw std::runtime_error("English UI key missing: "+key);
                    if(!(Signature(russianText)==Signature(translated->second)))
                        throw std::runtime_error("English UI placeholders differ: "+key);
                }
            }
            catch(const std::exception& exception)
            {
                next.locale="ru";next.english.clear();
                next.error="Английский пакет не подходит к этой версии игры. Включён русский интерфейс. Загрузите пакет языка заново.";
                next.diagnostic=exception.what();
            }
        }
    }
    catch(const std::exception& exception)
    {
        next.locale="ru";next.english.clear();
        next.error="Не удалось загрузить словарь интерфейса. Проверьте файлы игры.";
        next.diagnostic=exception.what();
    }
    state=std::move(next);error=state.diagnostic;return state.error.empty();
}

const std::string& Locale(){return state.locale;}
const std::string& Error(){return state.error;}
std::filesystem::path EnglishAlmanacPath(){return state.root/"languages"/"en"/"almanac.en.json";}
size_t RequiredKeyCount(){return state.russian.size();}

SexyString Text(const char* key)
{
    const auto& dictionary=state.locale=="en"?state.english:state.russian;
    const auto found=dictionary.find(key?key:"");
    return found==dictionary.end()?Sexy::StringToSexyString(key?key:""):Sexy::StringToSexyString(found->second);
}

SexyString FromLiteral(const SexyString& original)
{
    const auto found=state.bindings.find(Sexy::SexyStringToString(original));
    return found==state.bindings.end()?original:Text(found->second.c_str());
}
}
