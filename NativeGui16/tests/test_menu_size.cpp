#include "MenuSize.h"
#include <cassert>
#include <limits>
int main(){
 using menu_size::axis;
 assert(axis(0)==16 && axis(-1)==16);
 assert(axis(std::numeric_limits<float>::infinity())==16);
 assert(axis(std::numeric_limits<float>::quiet_NaN())==16);
 assert(axis(10000)==10000 && axis(10000)!=axis(0));
 for(float x=1;x<1000;x+=0.25f) assert(axis(x)==x);
 assert(axis(20)==20 && axis(560)==560 && axis(280)==280);
}
