#pragma once

#include <stdexcept>
#include <string>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Velocities : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(
			T value,
			VELOCITY_ENUM source_unit,
			VELOCITY_ENUM target_unit)
		{
			const double src_mps = Velocity_To_Mps(source_unit);
			const double dst_mps = Velocity_To_Mps(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_mps) / dst_mps);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		static constexpr Results<T> Convert(
			T value,
			VELOCITY_ENUM source_unit,
			TIME_SUBUNIT_ENUM source_subunit,
			VELOCITY_ENUM target_unit,
			TIME_SUBUNIT_ENUM target_subunit)
		{
			const double src_mps = Velocity_To_Mps(source_unit) / Subunit_To_Seconds(source_subunit);
			const double dst_mps = Velocity_To_Mps(target_unit) / Subunit_To_Seconds(target_subunit);

			const double converted = (source_unit == target_unit && source_subunit == target_subunit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_mps) / dst_mps);

			Results<T> results{};
			results.set_result(
				Format_Subunit_Symbol(source_unit, source_subunit),
				value,
				Format_Subunit_Symbol(target_unit, target_subunit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double INCH_IN_M = 0.0254;
		static constexpr double FOOT_IN_M = 0.3048;
		static constexpr double MILE_IN_M = 1609.344;
		static constexpr double KNOT_IN_MPS = 1852.0 / 3600.0; // international nautical mile per hour in m/s

		static constexpr double Velocity_To_Mps(VELOCITY_ENUM unit)
		{
			switch (unit)
			{
			case VELOCITY_ENUM::CENTIMETERS_PER_SECOND: return 0.01;
			case VELOCITY_ENUM::METERS_PER_SECOND:      return 1.0;
			case VELOCITY_ENUM::KILOMETERS_PER_HOUR:    return 1000.0 / 3600.0;
			case VELOCITY_ENUM::INCHES_PER_SECOND:      return INCH_IN_M;
			case VELOCITY_ENUM::FEET_PER_SECOND:        return FOOT_IN_M;
			case VELOCITY_ENUM::MILES_PER_HOUR:         return MILE_IN_M / 3600.0;
			case VELOCITY_ENUM::KNOTS:                  return KNOT_IN_MPS;
			default:
				throw std::invalid_argument("Invalid velocity unit.");
			}
		}

		static constexpr double Subunit_To_Seconds(TIME_SUBUNIT_ENUM subunit)
		{
			switch (subunit)
			{
			case TIME_SUBUNIT_ENUM::SECOND: return 1.0;
			case TIME_SUBUNIT_ENUM::MINUTE: return 60.0;
			case TIME_SUBUNIT_ENUM::HOUR:   return 3600.0;
			default:
				throw std::invalid_argument("Invalid time subunit.");
			}
		}

		static constexpr const char* Unit_Symbol(VELOCITY_ENUM unit)
		{
			switch (unit)
			{
			case VELOCITY_ENUM::CENTIMETERS_PER_SECOND: return "cm/s";
			case VELOCITY_ENUM::METERS_PER_SECOND:      return "m/s";
			case VELOCITY_ENUM::KILOMETERS_PER_HOUR:    return "km/h";
			case VELOCITY_ENUM::INCHES_PER_SECOND:      return "in/s";
			case VELOCITY_ENUM::FEET_PER_SECOND:        return "ft/s";
			case VELOCITY_ENUM::MILES_PER_HOUR:         return "mph";
			case VELOCITY_ENUM::KNOTS:                  return "kn";
			default:
				throw std::invalid_argument("Invalid velocity unit.");
			}
		}

		static constexpr const char* Subunit_Symbol(TIME_SUBUNIT_ENUM subunit)
		{
			switch (subunit)
			{
			case TIME_SUBUNIT_ENUM::SECOND: return "s";
			case TIME_SUBUNIT_ENUM::MINUTE: return "min";
			case TIME_SUBUNIT_ENUM::HOUR:   return "h";
			default:
				throw std::invalid_argument("Invalid time subunit.");
			}
		}

		static std::string Format_Subunit_Symbol(VELOCITY_ENUM unit, TIME_SUBUNIT_ENUM subunit)
		{
			return std::string(Unit_Symbol(unit)) + "/" + Subunit_Symbol(subunit);
		}
	};

	template <typename T>
	using velocity = Velocities<T>;
}