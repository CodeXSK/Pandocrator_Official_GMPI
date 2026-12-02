#include "../MenuUtf8.h"
#include <cassert>
int main(){using namespace menu_utf8;std::string ascii="LowPass=0, HighPass=1, BPass=2, Notch=4, Peak = 5, Low Shelf = 6, High Shelf = 7";assert(encode(decode(ascii))==ascii);std::string unicode="\xce\x95\xce\xbb\xce\xbb\xce\xac\xce\xb4\xce\xb1 \xf0\x9f\x8e\xb5";assert(encode(decode(unicode))==unicode);assert(decode("").empty());assert(encode(decode("\xff"))=="\xef\xbf\xbd");assert(encode(decode("\xed\xa0\x80"))=="\xef\xbf\xbd");assert(encode(decode("\xf4\x90\x80\x80"))=="\xef\xbf\xbd");assert(encode(decode("\xc2"))=="\xef\xbf\xbd");}
