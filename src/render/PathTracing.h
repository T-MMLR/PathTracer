#ifndef PT_PATH_TRACING_H
#define PT_PATH_TRACING_H

#pragma once

#include "PathTracer.h"
#include "scene/SceneNode.h"
#include "color/Spectrum.h"
#include "camera/Camera.h"
#include "film/Film.h"

namespace PT
{
	/**
	 * \brief Class that handles rendering a pixel using the path tracing algorithm.
	 */
	class PathTracing
	{
	public:
		/**
		 * \brief Constructor to initialize a PathTracing instance with a path depth and a russian roulette threshold.
		 * \param pathDepth The maximum depth (iteration/bounces count) of each path.
		 * \param russianRouletteThreshold The threshold (within [0 ; 1]) below which the threshold value has to be (if the path has more than 4 vertices) to enable russian roulette.
		 */
		explicit PathTracing(size_t pathDepth, Real russianRouletteThreshold);
		/**
		 * \brief Performs the rendering of a pixel of a tile using path tracing.
		 * \param pixelX The x coordinate of the pixel (in pixel coordinates of the film).
		 * \param pixelY The y coordinate of the pixel (in pixel coordinates of the film).
		 * \param tileX Tile ID x.
		 * \param tileY Tile ID y.
		 * \param samples The number of samples (iterations to repeat the algorithm) per pixel. Must be greater or equal to one.
		 * \param scene A pointer to the scene to render. Must not be nullptr.
		 * \param camera The camera to render the scene from.
		 * \param film A pointer to render the scene to. Must not be nullptr.
		 * \return A spectrum that represents the received luminance at this pixel, averaged from the samples.
		 */
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> Render(size_t pixelX, size_t pixelY, size_t tileX, size_t tileY, size_t samples, Scene *scene, Camera& camera, Film *film);
	private:
		size_t pathDepth;
		Real russianRouletteThreshold;
	};
} // namespace PT

#endif