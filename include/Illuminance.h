#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Illuminance : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, ILLUMINANCE_ENUM source_unit, ILLUMINANCE_ENUM target_unit)
		{
			const double src_lx = Illuminance_To_Lux(source_unit);
			const double dst_lx = Illuminance_To_Lux(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_lx) / dst_lx);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double FOOT_CANDLE_IN_LUX = 1.0 / (0.3048 * 0.3048); // ~10.7639104167 lx

		static constexpr double Illuminance_To_Lux(ILLUMINANCE_ENUM unit)
		{
			switch (unit)
			{
			case ILLUMINANCE_ENUM::LUX:          return 1.0;
			case ILLUMINANCE_ENUM::KILOLUX:      return 1000.0;
			case ILLUMINANCE_ENUM::PHOT:         return 10000.0; // 1 lm/cm^2
			case ILLUMINANCE_ENUM::FOOT_CANDLES: return FOOT_CANDLE_IN_LUX;
			default:
				throw std::invalid_argument("Invalid illuminance unit.");
			}
		}

		static constexpr const char* Unit_Symbol(ILLUMINANCE_ENUM unit)
		{
			switch (unit)
			{
			case ILLUMINANCE_ENUM::LUX:          return "lx";
			case ILLUMINANCE_ENUM::KILOLUX:      return "klx";
			case ILLUMINANCE_ENUM::PHOT:         return "ph";
			case ILLUMINANCE_ENUM::FOOT_CANDLES: return "fc";
			default:
				throw std::invalid_argument("Invalid illuminance unit.");
			}
		}
	};

	template <typename T>
	using illuminance = Illuminance<T>;
}