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

void Renderer::WaitAndClearFilm(Film* film)
{
	std::unique_lock lock(busyMutex);
	while (busyThreadsCount > 0)
	{
		busy.wait(lock);
	}

	film->Clear();
}

void Renderer::RenderScene(Scene* scene, Camera& camera, Film *film, AOV aov)
{
	size_t num_tiles_x = film->GetNumTilesX();
	size_t num_tiles_y = film->GetNumTilesY();
	for (size_t tile_x = 0; tile_x < num_tiles_x; tile_x++)
	{
		const size_t tile_end_x = std::min((tile_x + 1) * Film::TILE_SIZE, film->GetWidth());
		for (size_t tile_y = 0; tile_y < num_tiles_y; tile_y++)
		{
			const size_t tile_end_y = std::min((tile_y + 1) * Film::TILE_SIZE, film->GetHeight());
			AddTask(RenderTileTask(scene, camera, film,  tile_x * Film::TILE_SIZE, tile_y * Film::TILE_SIZE, tile_end_x, tile_end_y, tile_x, tile_y, aov));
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
