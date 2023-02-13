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
	class Renderer
	{
	public:
		Renderer();
		explicit Renderer(size_t numThreads);
		size_t GetNumThreads() const;
		void CancelRender();
		void AddTask(const RenderTileTask& task);
		size_t GetNumAwaitingTasks() const;
		void Wait();
		void WaitAndClearFilm(Film *film);
		void RenderScene(Scene* scene, Camera& camera, Film* film, std::optional<Bounds2<size_t>> renderRegion, AOV aov = AOV::BEAUTY);
	private:
		RenderTileTask GetTaskBlocking();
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