#ifndef PT_CHECK_H
#define PT_CHECK_H

#pragma once

#include <iostream>
#include <cstdlib>
#include <float.h>

#define QUOTE(v) #v
#define STR(v) QUOTE(v)

/** 
Checks that the condition is true. If it isn't, prints the condition and the message to std::cerr and terminates the program with exit code EXIT_FAILURE.
*/
#define CHECK(cond, msg) \
	do \
	{ \
		if (!(cond)) \
		{ \
			std::cerr << "[CHECK FAILED] " << __FILE__ << ":" << __LINE__ << " Condition " << STR(cond) << "'" << (msg) << "'." << std::endl; \
			exit(EXIT_FAILURE); \
		} \
	} while (0);

#endif

#define CHECK_EQ(value1, value2) CHECK((value1) == (value2), STR(value1)" is not equal to " STR(value2) )
#define CHECK_EQF(value1, value2) CHECK(abs((value1) - (value2)) < FLT_EPSILON, STR(value1)" is not equal to " STR(value2) )
#define CHECK_EQD(value1, value2) CHECK(abs((value1) - (value2)) < DBL_EPSILON, STR(value1)" is not equal to " STR(value2) )