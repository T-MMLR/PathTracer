#ifndef PT_RENDER_TILE_TASK_H
#define PT_RENDER_TILE_TASK_H

#pragma once

#include "math/matrix4.h"
#include "scene/Scene.h"
#include "film/Film.h"
#include "math/ray.h"
#include "render/PathTracing.h"

namespace PT
{
	using TaskId = size_t;
	class RenderTileTask
	{
	public:
		explicit RenderTileTask(Scene* scene, Camera& camera, Film* film, size_t start_x, size_t start_y, size_t end_x, size_t end_y, size_t tile_x, size_t tile_y, AOV aov = AOV::BEAUTY) : taskId{ nextTaskId++ }, scene{ scene }, camera{ camera }, film{ film }, startX{ start_x }, startY{ start_y }, endX{ end_x }, endY{ end_y }, tileX{ tile_x }, tileY{ tile_y }, aov{ aov } {}
		RenderTileTask(const RenderTileTask& t) : taskId{ t.taskId }, scene{ t.scene }, camera{ t.camera }, film{ t.film }, startX{ t.startX }, startY{ t.startY }, endX{ t.endX }, endY{ t.endY }, tileX{ t.tileX }, tileY{ t.tileY }, aov{ t.aov } {}
		[[nodiscard]] TaskId GetTaskId() const;
		void operator()();
	private:
		Vector3<Real> PerPixel(const RayHit& hit, PathTracing& pt, size_t pixel_x, size_t pixel_y, Real ndc_x, Real ndc_y) const;
	private:
		static TaskId nextTaskId;
		TaskId taskId;
		Scene* scene;
		Camera& camera;
		Film* film;
		size_t startX;
		size_t startY;
		size_t endX;
		size_t endY;
		size_t tileX;
		size_t tileY;
		AOV aov;
	};
} // namespace PT

#endif