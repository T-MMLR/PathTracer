#ifndef PT_RENDER_TILE_TASK_H
#define PT_RENDER_TILE_TASK_H

#pragma once

#include "PathTracer.h"
#include "shapes/Shape.h"
#include "scene/SceneLoader.h"
#include "math/matrix4.h"

namespace PT
{
	using TaskId = size_t;
	class RenderTileTask
	{
		explicit RenderTileTask(Scene* scene, Camera& camera, Film* film, FilmTile& tile, AOV aov = AOV::BEAUTY) : taskId{ nextTaskId++ }, scene{ scene }, camera{ camera }, film{ film }, tile{ tile }, aov{ aov } {}
		TaskId GetTaskId() const;
		void operator()();
	private:
		static TaskId nextTaskId;
		TaskId taskId;
		Scene* scene;
		Camera& camera;
		Film* film;
		FilmTile& tile;
		AOV aov;
	};
} // namespace PT

#endif