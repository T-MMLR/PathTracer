#ifndef PT_AOV_H
#define PT_AOV_H

#pragma once

namespace PT
{
	enum class AOV : int
	{
		BEAUTY,
		ALBEDO,
		SHAPE_UV,
		UV,
		WS_NORMALS,
		WS_POSITION,
		SHAPE_ID,
		NODE_ID,
		SCREEN_COORDINATES,
		DEPTH,
		AOV_NUM,
	};

	inline const char* AOV_NAMES[] = {
		"Beauty",
		"Albedo",
		"Shape parametric UV",
		"UV",
		"World space normals",
		"World space position",
		"Shape ID",
		"Node ID",
		"Screen coordinates",
		"Depth",
		"INVALID",
	};

	static_assert(std::size(AOV_NAMES) == static_cast<size_t>(AOV::AOV_NUM) + 1);
} // namespace PT

#endif