#ifndef PT_PROGRESS_H
#define PT_PROGRESS_H

#pragma once

#include <string>
#include <atomic>
#include <thread>
#include <chrono>

#include "PathTracer.h"

namespace PT
{
	class Progress
	{
	public:
		explicit Progress(std::string newTaskTitle, size_t numSteps);
		void WorkDone(size_t numStepsDone=1);
		Real GetPercentageDone() const;
		long long ElapsedTime() const;
	private:
		std::string taskTitle;
		size_t numSteps;
		std::atomic<size_t> counter;
		bool isFinished;
		std::chrono::system_clock::time_point startedTime;
		std::thread displayThread;
	};
} // namespace PT

#endif