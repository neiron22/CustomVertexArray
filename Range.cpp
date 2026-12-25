//Range.cpp
#include "Range.hpp"

Range::Range(unsigned short begin, unsigned short end){
	if (end > begin) {
		this->begin = begin;
		this->end = end;}
	else
	{	begin=0;
		end = 0;}
}
