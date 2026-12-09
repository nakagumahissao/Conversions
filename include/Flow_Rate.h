#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Flow_Rate : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::flow_rate_enum;
		using typename Base::volume_subunit_enum;
		using typename Base::time_subunit_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			FLOW_RATE_ENUM source_unit,
			FLOW_RATE_ENUM target_unit)
		{
			const double src_m3s = Flow_Rate_To_M3_Per_Sec(source_unit);
			const double dst_m3s = Flow_Rate_To_M3_Per_Sec(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_m3s) / dst_m3s);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		// Subunit overload: flow expressed via explicit volume and time subunits
		static constexpr Results<T> Convert(
			T value,
			VOLUME_SUBUNIT_ENUM source_volume,
			TIME_SUBUNIT_ENUM source_time,
			VOLUME_SUBUNIT_ENUM target_volume,
			TIME_SUBUNIT_ENUM target_time)
		{
			const double src_vol = Volume_Subunit_To_M3(source_volume);
			const double dst_vol = Volume_Subunit_To_M3(target_volume);
			const double src_sec = Time_Subunit_To_Sec(source_time);
			const double dst_sec = Time_Subunit_To_Sec(target_time);

			const double src_rate = (static_cast<double>(value) * src_vol) / src_sec;
			const double dst_rate = dst_vol / dst_sec;
			const double converted = (src_vol == dst_vol && src_sec == dst_sec)
				? static_cast<double>(value)
				: (src_rate / dst_rate);

			Results<T> results{};
			results.set_result(
				Volume_Subunit_Symbol(source_volume),
				value,
				Volume_Subunit_Symbol(target_volume),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double IN3_IN_M3 = 0.0254 * 0.0254 * 0.0254;
		static constexpr double FT3_IN_M3 = 1728.0 * IN3_IN_M3;
		static constexpr double US_GAL_IN_M3 = 231.0 * IN3_IN_M3;
		static constexpr double IMP_GAL_IN_M3 = 0.00454609;

		static constexpr double Flow_Rate_To_M3_Per_Sec(FLOW_RATE_ENUM unit)
		{
			switch (unit)
			{
			case FLOW_RATE_ENUM::CUBIC_METERS_PER_SECOND: return 1.0;
			case FLOW_RATE_ENUM::CUBIC_METERS_PER_MINUTE: return 1.0 / 60.0;
			case FLOW_RATE_ENUM::CUBIC_METERS_PER_HOUR:   return 1.0 / 3600.0;
			case FLOW_RATE_ENUM::LITERS_PER_SECOND:       return 0.001;
			case FLOW_RATE_ENUM::LITERS_PER_MINUTE:       return 0.001 / 60.0;
			case FLOW_RATE_ENUM::LITERS_PER_HOUR:         return 0.001 / 3600.0;
			case FLOW_RATE_ENUM::CUBIC_FEET_PER_SECOND:   return FT3_IN_M3;
			case FLOW_RATE_ENUM::CUBIC_FEET_PER_MINUTE:   return FT3_IN_M3 / 60.0;
			case FLOW_RATE_ENUM::CUBIC_FEET_PER_HOUR:     return FT3_IN_M3 / 3600.0;
			case FLOW_RATE_ENUM::US_GALLONS_PER_SECOND:   return US_GAL_IN_M3;
			case FLOW_RATE_ENUM::US_GALLONS_PER_MINUTE:   return US_GAL_IN_M3 / 60.0;
			case FLOW_RATE_ENUM::US_GALLONS_PER_HOUR:     return US_GAL_IN_M3 / 3600.0;
			case FLOW_RATE_ENUM::IMPERIAL_GALLONS_PER_MINUTE: return IMP_GAL_IN_M3 / 60.0;
			case FLOW_RATE_ENUM::IMPERIAL_GALLONS_PER_HOUR:   return IMP_GAL_IN_M3 / 3600.0;
			default:
				throw std::invalid_argument("Invalid flow rate unit.");
			}
		}

		static constexpr const char* Unit_Symbol(FLOW_RATE_ENUM unit)
		{
			switch (unit)
			{
			case FLOW_RATE_ENUM::CUBIC_METERS_PER_SECOND:     return "m^3/s";
			case FLOW_RATE_ENUM::CUBIC_METERS_PER_MINUTE:     return "m^3/min";
			case FLOW_RATE_ENUM::CUBIC_METERS_PER_HOUR:       return "m^3/h";
			case FLOW_RATE_ENUM::LITERS_PER_SECOND:           return "L/s";
			case FLOW_RATE_ENUM::LITERS_PER_MINUTE:           return "L/min";
			case FLOW_RATE_ENUM::LITERS_PER_HOUR:             return "L/h";
			case FLOW_RATE_ENUM::CUBIC_FEET_PER_SECOND:       return "ft^3/s";
			case FLOW_RATE_ENUM::CUBIC_FEET_PER_MINUTE:       return "ft^3/min";
			case FLOW_RATE_ENUM::CUBIC_FEET_PER_HOUR:         return "ft^3/h";
			case FLOW_RATE_ENUM::US_GALLONS_PER_SECOND:       return "gal/s";
			case FLOW_RATE_ENUM::US_GALLONS_PER_MINUTE:       return "gpm";
			case FLOW_RATE_ENUM::US_GALLONS_PER_HOUR:         return "gph";
			case FLOW_RATE_ENUM::IMPERIAL_GALLONS_PER_MINUTE: return "imp gpm";
			case FLOW_RATE_ENUM::IMPERIAL_GALLONS_PER_HOUR:   return "imp gph";
			default:
				throw std::invalid_argument("Invalid flow rate unit.");
			}
		}

		static constexpr double Volume_Subunit_To_M3(VOLUME_SUBUNIT_ENUM unit)
		{
			switch (unit)
			{
			case VOLUME_SUBUNIT_ENUM::CUBIC_CENTIMETERS: return 1e-6;
			case VOLUME_SUBUNIT_ENUM::MILLILITERS:       return 1e-6;
			case VOLUME_SUBUNIT_ENUM::LITERS:            return 0.001;
			case VOLUME_SUBUNIT_ENUM::CUBIC_METERS:      return 1.0;
			case VOLUME_SUBUNIT_ENUM::CUBIC_INCHES:      return IN3_IN_M3;
			case VOLUME_SUBUNIT_ENUM::CUBIC_FEET:        return FT3_IN_M3;
			case VOLUME_SUBUNIT_ENUM::US_GALLONS:        return US_GAL_IN_M3;
			case VOLUME_SUBUNIT_ENUM::IMPERIAL_GALLONS:  return IMP_GAL_IN_M3;
			default:
				throw std::invalid_argument("Invalid volume subunit.");
			}
		}

		static constexpr const char* Volume_Subunit_Symbol(VOLUME_SUBUNIT_ENUM unit)
		{
			switch (unit)
			{
			case VOLUME_SUBUNIT_ENUM::CUBIC_CENTIMETERS: return "cm^3";
			case VOLUME_SUBUNIT_ENUM::MILLILITERS:       return "mL";
			case VOLUME_SUBUNIT_ENUM::LITERS:            return "L";
			case VOLUME_SUBUNIT_ENUM::CUBIC_METERS:      return "m^3";
			case VOLUME_SUBUNIT_ENUM::CUBIC_INCHES:      return "in^3";
			case VOLUME_SUBUNIT_ENUM::CUBIC_FEET:        return "ft^3";
			case VOLUME_SUBUNIT_ENUM::US_GALLONS:        return "gal";
			case VOLUME_SUBUNIT_ENUM::IMPERIAL_GALLONS:  return "imp gal";
			default:
				throw std::invalid_argument("Invalid volume subunit.");
			}
		}

		static constexpr double Time_Subunit_To_Sec(TIME_SUBUNIT_ENUM unit)
		{
			switch (unit)
			{
			case TIME_SUBUNIT_ENUM::MILLISECONDS: return 0.001;
			case TIME_SUBUNIT_ENUM::SECONDS:      return 1.0;
			case TIME_SUBUNIT_ENUM::MINUTES:      return 60.0;
			case TIME_SUBUNIT_ENUM::HOURS:        return 3600.0;
			case TIME_SUBUNIT_ENUM::DAYS:         return 86400.0;
			default:
				throw std::invalid_argument("Invalid time subunit.");
			}
		}
	};
}