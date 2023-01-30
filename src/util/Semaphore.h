#ifndef PT_SEMAPHORE_H
#define PT_SEMAPHORE_H

#pragma once
#include <mutex>

#include "check.h"

namespace PT
{
	class Semaphore
	{
	public:
		explicit Semaphore(size_t n) : n{n}, count{n}
		{
			CHECK(n > 0, "The semaphore max count should be a strictly positive number.");
		}

		void Barrier(size_t numberToReach)
		{
			std::unique_lock lock{ mutex };
			while (count >= numberToReach) {
				cv.wait(lock);
			}
		}

		void Take(size_t numberToTake=1)
		{
			std::unique_lock lock{ mutex };
			while (count < numberToTake) {
				cv.wait(lock);
			}
			// Class invariant : in this implementation of semaphore, count is not allowed to be below zero
			CHECK(count >= numberToTake, "Can't call Take on a semaphore that has a count below or equal to zero.");
			count -= numberToTake;
		}

		void Give(size_t numberToGive=1)
		{
			std::unique_lock lock{ mutex };
			CHECK(numberToGive > 0, "Can't call Give with a numberToGive of zero.");
			CHECK(count + numberToGive <= n, "Can't call Give on a semaphore with numberToGive that will make count greater than n.");
			count += numberToGive;
			for (size_t i = 0; i < numberToGive; i++)
			{
				cv.notify_one();
			}
		}

		const size_t n;
	private:
		std::mutex mutex;
		std::condition_variable cv;
		size_t count;
	};
} // namespace PT

#endif