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
		MATERIAL_ID,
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
		"Material ID",
		"Screen coordinates",
		"Depth",
		"INVALID",
	};

	static_assert(std::size(AOV_NAMES) == static_cast<size_t>(AOV::AOV_NUM) + 1);


	enum class AOVTypeDesc
	{
		RGB255,
		FLOAT,
		INVALID,
	};

	constexpr AOVTypeDesc GetAOVType(AOV aov)
	{
		switch(aov) {
		case AOV::BEAUTY: return AOVTypeDesc::RGB255;
		case AOV::ALBEDO: return AOVTypeDesc::RGB255;
		case AOV::SHAPE_UV: return AOVTypeDesc::FLOAT;
		case AOV::UV: return AOVTypeDesc::FLOAT;
		case AOV::WS_NORMALS: return AOVTypeDesc::FLOAT;
		case AOV::WS_POSITION: return AOVTypeDesc::FLOAT;
		case AOV::SHAPE_ID: return AOVTypeDesc::RGB255;
		case AOV::NODE_ID: return AOVTypeDesc::RGB255;
		case AOV::MATERIAL_ID: return AOVTypeDesc::RGB255;
		case AOV::SCREEN_COORDINATES: return AOVTypeDesc::FLOAT;
		case AOV::DEPTH: return AOVTypeDesc::FLOAT;
		default: 
			return AOVTypeDesc::INVALID;
		}
	
	}

} // namespace PT

#endif