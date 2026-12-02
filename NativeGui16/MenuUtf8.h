#pragma once
#include <string>
#include <string_view>
#include <cstdint>
namespace menu_utf8 {
inline void appendWide(std::wstring& out, uint32_t cp) {
 if constexpr(sizeof(wchar_t)==2) { if(cp>0xffff){cp-=0x10000;out.push_back(static_cast<wchar_t>(0xd800+(cp>>10)));out.push_back(static_cast<wchar_t>(0xdc00+(cp&1023)));return;} }
 out.push_back(static_cast<wchar_t>(cp));
}
inline std::wstring decode(std::string_view s) {
 std::wstring out;out.reserve(s.size());
 for(size_t i=0;i<s.size();) {
  const auto a=static_cast<uint8_t>(s[i++]);uint32_t cp=a;unsigned n=0;uint32_t min=0;
  if(a<0x80){} else if(a>=0xc2&&a<=0xdf){cp=a&31;n=1;min=0x80;}else if(a>=0xe0&&a<=0xef){cp=a&15;n=2;min=0x800;}else if(a>=0xf0&&a<=0xf4){cp=a&7;n=3;min=0x10000;}else {appendWide(out,0xfffd);continue;}
  if(n){size_t j=i;unsigned k=0;for(;k<n&&j<s.size();++k,++j){auto b=static_cast<uint8_t>(s[j]);if((b&0xc0)!=0x80)break;cp=(cp<<6)|(b&63);}if(k!=n){appendWide(out,0xfffd);continue;}i=j;if(cp<min||cp>0x10ffff||(cp>=0xd800&&cp<=0xdfff))cp=0xfffd;}
  appendWide(out,cp);
 }return out;
}
inline std::string encode(std::wstring_view s){std::string out;for(size_t i=0;i<s.size();++i){uint32_t cp=static_cast<uint32_t>(s[i]);if constexpr(sizeof(wchar_t)==2){if(cp>=0xd800&&cp<=0xdbff&&i+1<s.size()){uint32_t lo=static_cast<uint32_t>(s[i+1]);if(lo>=0xdc00&&lo<=0xdfff){cp=0x10000+((cp-0xd800)<<10)+(lo-0xdc00);++i;}}}if(cp>0x10ffff||(cp>=0xd800&&cp<=0xdfff))cp=0xfffd;if(cp<0x80)out.push_back(char(cp));else if(cp<0x800){out.push_back(char(0xc0|(cp>>6)));out.push_back(char(0x80|(cp&63)));}else if(cp<0x10000){out.push_back(char(0xe0|(cp>>12)));out.push_back(char(0x80|((cp>>6)&63)));out.push_back(char(0x80|(cp&63)));}else{out.push_back(char(0xf0|(cp>>18)));out.push_back(char(0x80|((cp>>12)&63)));out.push_back(char(0x80|((cp>>6)&63)));out.push_back(char(0x80|(cp&63)));}}return out;}
}
