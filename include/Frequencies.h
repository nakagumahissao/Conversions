#pragma once

#include <stdexcept>
#include <string>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Frequencies : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, FREQUENCY_ENUM source_unit, FREQUENCY_ENUM target_unit)
		{
			const double src_hz = Frequency_To_Hz(source_unit);
			const double dst_hz = Frequency_To_Hz(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_hz) / dst_hz);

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
			FREQUENCY_ENUM source_unit,
			TIME_SUBUNIT_ENUM source_subunit,
			FREQUENCY_ENUM target_unit,
			TIME_SUBUNIT_ENUM target_subunit)
		{
			const double src_hz = Frequency_To_Hz(source_unit) / Subunit_To_Seconds(source_subunit);
			const double dst_hz = Frequency_To_Hz(target_unit) / Subunit_To_Seconds(target_subunit);

			const double converted = (source_unit == target_unit && source_subunit == target_subunit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_hz) / dst_hz);

			Results<T> results{};
			results.set_result(
				Format_Subunit_Symbol(source_unit, source_subunit),
				value,
				Format_Subunit_Symbol(target_unit, target_subunit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double Frequency_To_Hz(FREQUENCY_ENUM unit)
		{
			switch (unit)
			{
			case FREQUENCY_ENUM::MILLIHERTZ:             return 1e-3;
			case FREQUENCY_ENUM::HERTZ:                  return 1.0;
			case FREQUENCY_ENUM::KILOHERTZ:              return 1000.0;
			case FREQUENCY_ENUM::MEGAHERTZ:              return 1000000.0;
			case FREQUENCY_ENUM::GIGAHERTZ:              return 1000000000.0;
			case FREQUENCY_ENUM::REVOLUTIONS_PER_MINUTE: return 1.0 / 60.0;
			default:
				throw std::invalid_argument("Invalid frequency unit.");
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

		static constexpr const char* Unit_Symbol(FREQUENCY_ENUM unit)
		{
			switch (unit)
			{
			case FREQUENCY_ENUM::MILLIHERTZ:             return "mHz";
			case FREQUENCY_ENUM::HERTZ:                  return "Hz";
			case FREQUENCY_ENUM::KILOHERTZ:              return "kHz";
			case FREQUENCY_ENUM::MEGAHERTZ:              return "MHz";
			case FREQUENCY_ENUM::GIGAHERTZ:              return "GHz";
			case FREQUENCY_ENUM::REVOLUTIONS_PER_MINUTE: return "RPM";
			default:
				throw std::invalid_argument("Invalid frequency unit.");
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

		static std::string Format_Subunit_Symbol(FREQUENCY_ENUM unit, TIME_SUBUNIT_ENUM subunit)
		{
			return std::string(Unit_Symbol(unit)) + "/" + Subunit_Symbol(subunit);
		}
	};

	template <typename T>
	using frequency = Frequencies<T>;
}