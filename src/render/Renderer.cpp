#include "render/Renderer.h"

#include "check.h"

using namespace PT;

Renderer::Renderer() : Renderer(std::thread::hardware_concurrency())
{
}

Renderer::Renderer(size_t numThreads) : busyThreadsCount{0}
{
	CHECK(numThreads > 0, "The number of threads should be at least one.");
	std::unique_lock lock(awaitingTasksQueueMutex);
	threadPool.resize(numThreads);
	for (size_t thread_index = 0; thread_index < numThreads; thread_index++)
	{
		threadPool[thread_index] = std::thread{ RenderJob, thread_index, this };
		// The threads are detached so that their resources are collected by the OS when the program terminates
		threadPool[thread_index].detach();
	}
}

size_t Renderer::GetNumThreads() const
{
	return threadPool.size();
}

void Renderer::CancelRender()
{
	std::unique_lock lock(awaitingTasksQueueMutex );
	awaitingTasks = std::queue<RenderTileTask>{};
}

void Renderer::AddTask(const RenderTileTask& task)
{
	std::unique_lock lock( awaitingTasksQueueMutex );
	awaitingTasks.push(task);
	tasksAvailable.notify_one();
}

size_t Renderer::GetNumAwaitingTasks() const
{
	std::unique_lock lock(awaitingTasksQueueMutex);
	return awaitingTasks.size();
}

void Renderer::Wait()
{
	std::unique_lock lock(busyMutex);
	while (busyThreadsCount > 0)
	{
		busy.wait(lock);
	}
}

void Renderer::WaitAndClearFilm(Film* film)
{
	std::unique_lock lock(busyMutex);
	while (busyThreadsCount > 0)
	{
		busy.wait(lock);
	}

	film->Clear();
}

void Renderer::RenderScene(Scene* scene, Camera& camera, Film *film, std::optional<Bounds2<size_t>> renderRegion, AOV aov)
{
	size_t num_tiles_x = film->GetNumTilesX();
	size_t num_tiles_y = film->GetNumTilesY();
	size_t width = film->GetWidth();
	size_t height = film->GetHeight();
	size_t startX = 0;
	size_t startY = 0;

	if (renderRegion.has_value())
	{
		num_tiles_x = static_cast<size_t>(std::ceil(renderRegion->GetSize().GetX() / static_cast<double>(Film::TILE_SIZE)));
		num_tiles_y = static_cast<size_t>(std::ceil(renderRegion->GetSize().GetY() / static_cast<double>(Film::TILE_SIZE)));
		width = renderRegion->GetSize().GetX();
		height = renderRegion->GetSize().GetY();
		startX = renderRegion->GetOrigin().GetX();
		startY = renderRegion->GetOrigin().GetY();
	}

	for (size_t tile_x = 0; tile_x < num_tiles_x; tile_x++)
	{
		const size_t tile_end_x = std::min(startX + (tile_x + 1) * Film::TILE_SIZE, startX + width);
		for (size_t tile_y = 0; tile_y < num_tiles_y; tile_y++)
		{
			const size_t tile_end_y = std::min(startY + (tile_y + 1) * Film::TILE_SIZE, startY + height);
			AddTask(RenderTileTask(scene, camera, film, startX + tile_x * Film::TILE_SIZE, startY + tile_y * Film::TILE_SIZE, tile_end_x, tile_end_y, tile_x, tile_y, aov));
		}
	}
		
}

RenderTileTask Renderer::GetTaskBlocking()
{
	std::unique_lock lock(awaitingTasksQueueMutex );
	while (awaitingTasks.empty()) {
		tasksAvailable.wait(lock);
	}
	RenderTileTask task = awaitingTasks.front();
	awaitingTasks.pop();
	return task;
}

void Renderer::RenderJob(size_t threadIndex, Renderer* renderer)
{
	while (true)
	{
		RenderTileTask task = std::move(renderer->GetTaskBlocking());

		std::unique_lock lock(renderer->busyMutex);
		renderer->busyThreadsCount++;
		lock.unlock();

		task();

		lock.lock();
		renderer->busyThreadsCount--;
		renderer->busy.notify_one();
		lock.unlock();
	}
}
