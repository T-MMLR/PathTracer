#ifndef PT_CHECK_H
#define PT_CHECK_H

#pragma once

#include <iostream>
#include <sstream>
#include <cstdlib>
#include <float.h>
#define NOMINMAX
#include <windows.h>
#include <WinBase.h>

#define QUOTE(v) #v
#define STR(v) QUOTE(v)

#ifdef _DEBUG
/**
 * \brief Debug macro that checks if a condition is true and prints the error message to stderr and debug output while pausing in the debugger if it is false.
 * \param cond The boolean condition to check.
 * \param msg The message to display if the condition is false.
 */
#define CHECK(cond, msg) \
	do \
	{ \
		if (!(cond)) \
		{ \
			std::stringstream sstream{}; \
			sstream << "[CHECK FAILED] " << __FILE__ << ":" << __LINE__ << " Condition " << STR(cond) << " '" << (msg) << "'." << std::endl; \
			std::cerr << sstream.str() << std::endl; \
			OutputDebugString(sstream.str().c_str()); \
			DebugBreak(); \
			exit(EXIT_FAILURE); \
		} \
	} while (0)
#else
/**
 * \brief Non-debug macro that checks if a condition is true and prints the error message to stderr and calling exit with an error code  if it is false.
 * \param cond The boolean condition to check.
 * \param msg The message to display if the condition is false.
 */
#define CHECK(cond, msg) \
	do \
	{ \
		if (!(cond)) \
		{ \
			std::cerr << "[CHECK FAILED] " << __FILE__ << ":" << __LINE__ << " Condition " << STR(cond) << " '" << (msg) << "'." << std::endl; \
			exit(EXIT_FAILURE); \
		} \
	} while (0)
#endif


#define CHECK_EQ(value1, value2) CHECK((value1) == (value2), STR(value1)" is not equal to " STR(value2) )
#define CHECK_EQF(value1, value2) CHECK(Equals(static_cast<float>(value1), static_cast<float>(value2)), STR(value1)" is not equal to " STR(value2) )
#define CHECK_EQD(value1, value2) CHECK(Equals(static_cast<double>(value1), static_cast<double>(value2)), STR(value1)" is not equal to " STR(value2) )

#endif