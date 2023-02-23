#include "util/Progress.h"
#include "util/check.h"

using namespace PT;

Progress::Progress(std::string taskTitle, size_t numSteps) : taskTitle{std::move(taskTitle)}, numSteps{numSteps}, counter {0}, isFinished{false}
{
	CHECK(numSteps > 0, "The number of steps must be greater than zero.");
	startedTime = std::chrono::system_clock::now();
	displayThread = std::thread{ [=, this]()
	{
			while (!isFinished)
			{
				using namespace std::chrono_literals;
				std::this_thread::sleep_for(500ms);
				std::cout << this->taskTitle << " : " << std::format("{:5.2}", GetPercentageDone() * 100) << "% (" << ElapsedTime() << "ms)" << std::endl;
			}
			std::cout << this->taskTitle << " done in : " << ElapsedTime() << "ms" << std::endl;
	} };
	displayThread.detach();
}

void Progress::WorkDone(size_t numStepsDone)
{
	CHECK(numStepsDone > 0, "The number of steps done must be greater than zero.");
	CHECK(!isFinished, "The task is already finished. numSteps has been reached.");
	counter += numStepsDone;
	if (counter >= numSteps)
	{
		isFinished = true;
	}
}

Real Progress::GetPercentageDone() const
{
	return static_cast<Real>(counter) / static_cast<Real>(numSteps);
}

long long Progress::ElapsedTime() const
{
	std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
	long long elapsedTime = std::chrono::duration_cast<std::chrono::milliseconds>(now - startedTime).count();
	return elapsedTime;
}
