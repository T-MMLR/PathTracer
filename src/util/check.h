#ifndef PT_CHECK_H
#define PT_CHECK_H

#pragma once

#include <iostream>
#include <cstdlib>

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
			std::cerr << "[CHECK FAILED] Condition " << STR(cond) << "'" << (msg) << "'." << std::endl; \
			exit(EXIT_FAILURE); \
		} \
	} while (0);

#endif