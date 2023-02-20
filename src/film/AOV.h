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
	
	/*template<AOV aov>
	struct AOVType
	{};

	template<>
	struct AOVType<AOV::ALBEDO>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::SHAPE_UV>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::UV>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::WS_NORMALS>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::WS_POSITION>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::SHAPE_ID>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::NODE_ID>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::MATERIAL_ID>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::SCREEN_COORDINATES>
	{
		using type = RGB255Color;
	};

	template<>
	struct AOVType<AOV::DEPTH>
	{
		using type = RGB255Color;
	};

	template<AOV aov>
	using aov_type = typename AOVType<aov>::type;*/

} // namespace PT

#endif