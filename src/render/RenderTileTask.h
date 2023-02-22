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
	/**
	 * \brief Type for tasks IDs.
	 */
	using TaskId = size_t;

	/**
	 * \brief Represents a rendering task for a tile of the film. Contains all data to identify the tile, along with references to the film to render to, the scene and the camera.
	 * This class overrides the function call operator. A RenderTileTask is a functor that can be called (without parameters) to execute the rendering task.
	 */
	class RenderTileTask
	{
	public:
		/**
		 * \brief Constructor to initialize a RenderTileTask instance. A task ID is automatically assigned to each instance, in incremental order.
		 * \param scene A pointer to the scene to render. Must not be nullptr.
		 * \param camera A reference to the camera to render the scene from.
		 * \param film A pointer to the film to render the scene to. Must not be nullptr.
		 * \param start_x Start x coordinate (in pixel coordinates of the film) of the tile.
		 * \param start_y Start y coordinate (in pixel coordinates of the film) of the tile.
		 * \param end_x Exclusive end x coordinate (in pixel coordinates of the film) of the tile.
		 * \param end_y Exclusive end y coordinate (in pixel coordinates of the film) of the tile.
		 * \param tile_x Tile ID x.
		 * \param tile_y Tile ID y.
		 * \param aov The AOV to render, by default, the AOV::BEAUTY AOV is used.
		 */
		explicit RenderTileTask(Scene* scene, Camera& camera, Film* film, size_t start_x, size_t start_y, size_t end_x, size_t end_y, size_t tile_x, size_t tile_y, AOV aov = AOV::BEAUTY) : taskId{ nextTaskId++ }, scene{ scene }, camera{ camera }, film{ film }, startX{ start_x }, startY{ start_y }, endX{ end_x }, endY{ end_y }, tileX{ tile_x }, tileY{ tile_y }, aov{ aov } {}
		/**
		 * \brief Copy constructor.
		 * \param t The RenderTileTask to copy from.
		 */
		RenderTileTask(const RenderTileTask& t) : taskId{ t.taskId }, scene{ t.scene }, camera{ t.camera }, film{ t.film }, startX{ t.startX }, startY{ t.startY }, endX{ t.endX }, endY{ t.endY }, tileX{ t.tileX }, tileY{ t.tileY }, aov{ t.aov } {}
		/**
		 * \brief Getter for the task ID.
		 * \return The task ID.
		 */
		[[nodiscard]] TaskId GetTaskId() const;
		/**
		 * \brief Executes the task, renders the tile and merges it with the film.
		 */
		void operator()();
	private:
		/**
		 * \brief Method called inside of the function call operator, computes the linear RGB (within [0 ; 1]) color of each pixel of the tile. Only gets called once per pixel (the number of samples is used within that method).
		 * It is only called after a basic ray-casting step that determines if the initial ray hits an object. In that case, the method is called. Otherwise, a transparent checker is drawn.
		 * \param hit The initial ray hit. The rendering method if free to ignore it and just cast a new ray from the pixel again. This is used for basic ray-casting to determine if the background is transparent.
		 * \param pt The PathTracing instance that can be used (if the AOV is AOV::BEAUTY).
		 * \param pixel_x x coordinate of the pixel (in pixel coordinates of the film).
		 * \param pixel_y y coordinate of the pixel (in pixel coordinates of the film).
		 * \param ndc_x NDC [-1 ; 1] coordinate of the pixel.
		 * \param ndc_y NDC [-1 ; 1] coordinate of the pixel.
		 * \return The linear RGB [0 ; 1] color of each pixel of the tile. The color has already been tonemapped and divided by the number of samples (in the case of path tracing).
		 */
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