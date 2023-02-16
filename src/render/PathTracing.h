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
	class PathTracing
	{
	public:
		explicit PathTracing(size_t pathDepth, Real russianRouletteThreshold);
		Spectrum<Real, NUM_SPECTRAL_SAMPLES> Render(size_t pixelX, size_t pixelY, size_t tileX, size_t tileY, size_t samples, Scene *scene, Camera& camera, Film *film);
	private:
		size_t pathDepth;
		Real russianRouletteThreshold;
	};
} // namespace PT

#endif