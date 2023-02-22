#ifndef PT_RENDERER_H
#define PT_RENDERER_H

#pragma once

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <optional>

#include "render/RenderTileTask.h"
#include "math/bounds.h"

namespace PT
{
	/**
	 * \brief Class that manages allocation rendering tasks, synchronizing them and keeping track of active tasks.
	 * The tasks are stored in a queue (FIFO order), meaning that threads will start executing them in insertion order.
	 */
	class Renderer
	{
	public:
		/**
		 * \brief Default constructor, creates a Renderer instance that will use std::thread::hardware_concurrency() threads.
		 */
		Renderer();
		/**
		 * \brief Constructor that creates a Renderer instance, that will use the specified number of threads.
		 * \param numThreads The number of threads to use, must be strictly greater than 0.
		 */
		explicit Renderer(size_t numThreads);
		/**
		 * \brief Getter for the number of threads that this Renderer instance can use. This is not the number of currently active threads.
		 * \return The number of allowed threads.
		 */
		size_t GetNumThreads() const;
		/**
		 * \brief Cancels any awaiting task. The currently running tasks can't be stopped. This method might block, because it needs to acquire a mutex on the task queue.
		 */
		void CancelRender();
		/**
		 * \brief Adds a new task to the end of the task queue. This method might block, because it needs to acquire a mutex on the task queue.
		 * \param task The task to add.
		 */
		void AddTask(const RenderTileTask& task);
		/**
		 * \brief Gets the number of tasks still in the task queue. This method might block, because it needs to acquire a mutex on the task queue.
		 * \return The number of tasks waiting to be executed.
		 */
		size_t GetNumAwaitingTasks() const;
		/**
		 * \brief Waits (blocking the execution) for all threads to stop. You should call CancelRender first, to empty the awaiting task queue, and then this method to wait for the threads to finish executing the running tasks. This method might block.
		 */
		void Wait();
		/**
		 * \brief Same as Wait, but clears the film once all threads have stopped. This method might block.
		 * \param film The film to clear, must not be nullptr.
		 */
		void WaitAndClearFilm(Film *film);
		/**
		 * \brief Creates and adds all rendering tasks to this Renderer instance, for rendering the scene with the specified settings. This is more practical than calling creating tasks and adding them with AddTask manually.
		 * \param scene The scene to render. Must not be nullptr.
		 * \param camera The camera to use for rendering.
		 * \param film The film to render the scene to. Must not be nullptr.
		 * \param renderRegion An optional render region (in pixel coordinates) to limit the rendering to a rectangular area of the film. The behaviour is unspecified if the render region doesn't fit within the film's bounds. If std::nullopt is used, the whole film will be rendered.
		 * \param aov The AOV to render, by default, the AOV::BEAUTY AOV is used.
		 */
		void RenderScene(Scene* scene, Camera& camera, Film* film, std::optional<Bounds2<size_t>> renderRegion, AOV aov = AOV::BEAUTY);
	private:
		/**
		 * \brief Pops a task of the task queue and return it. This method might block, because it needs to acquire a mutex on the task queue.
		 * \return The oldest task of the task queue.
		 */
		RenderTileTask GetTaskBlocking();
		/**
		 * \brief The runnable function that will be executed by each thread.
		 * \param threadIndex The index of the thread (from 0 to threadPool.size()).
		 * \param renderer A pointer to this Renderer instance, so that threads can signal if they have finished a task, and request another one.
		 */
		static void RenderJob(size_t threadIndex, Renderer* renderer);
	private:
		mutable std::mutex awaitingTasksQueueMutex;
		std::queue<RenderTileTask> awaitingTasks;
		std::vector<std::thread> threadPool;
		std::condition_variable tasksAvailable;
		size_t busyThreadsCount;
		std::condition_variable busy;
		std::mutex busyMutex;
	};
} // namespace PT

#endif