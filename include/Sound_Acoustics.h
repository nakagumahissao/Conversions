#pragma once

#include <cmath>
#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Sound_Acoustics : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert_Sound_Pressure(
			T value,
			SOUND_PRESSURE_ENUM source_unit,
			SOUND_PRESSURE_ENUM target_unit)
		{
			const double v = static_cast<double>(value);
			const double pascals = To_Pascals(v, source_unit);
			const double converted = (source_unit == target_unit)
				? v
				: From_Pascals(pascals, target_unit);

			Results<T> results{};
			results.set_result(
				Sound_Pressure_Symbol(source_unit),
				value,
				Sound_Pressure_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

		static constexpr Results<T> Convert_Sound_Power(
			T value,
			SOUND_POWER_ENUM source_unit,
			SOUND_POWER_ENUM target_unit)
		{
			const double v = static_cast<double>(value);
			const double watts = To_Watts(v, source_unit);
			const double converted = (source_unit == target_unit)
				? v
				: From_Watts(watts, target_unit);

			Results<T> results{};
			results.set_result(
				Sound_Power_Symbol(source_unit),
				value,
				Sound_Power_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double REF_SOUND_PRESSURE_PA = 20e-6; // 20 uPa
		static constexpr double REF_SOUND_POWER_W = 1e-12;    // 1 pW

		static constexpr double To_Pascals(double val, SOUND_PRESSURE_ENUM unit)
		{
			switch (unit)
			{
			case SOUND_PRESSURE_ENUM::PASCALS:
				return val;
			case SOUND_PRESSURE_ENUM::DB_SPL:
				return REF_SOUND_PRESSURE_PA * std::pow(10.0, val / 20.0);
			default:
				throw std::invalid_argument("Invalid sound pressure unit.");
			}
		}

		static constexpr double From_Pascals(double pascals, SOUND_PRESSURE_ENUM unit)
		{
			switch (unit)
			{
			case SOUND_PRESSURE_ENUM::PASCALS:
				return pascals;
			case SOUND_PRESSURE_ENUM::DB_SPL:
				if (pascals <= 0.0)
				{
					throw std::invalid_argument("Sound pressure in Pa must be positive when converting to dB SPL.");
				}
				return 20.0 * std::log10(pascals / REF_SOUND_PRESSURE_PA);
			default:
				throw std::invalid_argument("Invalid sound pressure unit.");
			}
		}

		static constexpr const char* Sound_Pressure_Symbol(SOUND_PRESSURE_ENUM unit)
		{
			switch (unit)
			{
			case SOUND_PRESSURE_ENUM::PASCALS: return "Pa";
			case SOUND_PRESSURE_ENUM::DB_SPL:  return "dB SPL";
			default:
				throw std::invalid_argument("Invalid sound pressure unit.");
			}
		}

		static constexpr double To_Watts(double val, SOUND_POWER_ENUM unit)
		{
			switch (unit)
			{
			case SOUND_POWER_ENUM::WATTS:
				return val;
			case SOUND_POWER_ENUM::DB_SWL:
				return REF_SOUND_POWER_W * std::pow(10.0, val / 10.0);
			default:
				throw std::invalid_argument("Invalid sound power unit.");
			}
		}

		static constexpr double From_Watts(double watts, SOUND_POWER_ENUM unit)
		{
			switch (unit)
			{
			case SOUND_POWER_ENUM::WATTS:
				return watts;
			case SOUND_POWER_ENUM::DB_SWL:
				if (watts <= 0.0)
				{
					throw std::invalid_argument("Sound power in W must be positive when converting to dB SWL.");
				}
				return 10.0 * std::log10(watts / REF_SOUND_POWER_W);
			default:
				throw std::invalid_argument("Invalid sound power unit.");
			}
		}

		static constexpr const char* Sound_Power_Symbol(SOUND_POWER_ENUM unit)
		{
			switch (unit)
			{
			case SOUND_POWER_ENUM::WATTS:  return "W";
			case SOUND_POWER_ENUM::DB_SWL: return "dB SWL";
			default:
				throw std::invalid_argument("Invalid sound power unit.");
			}
		}
	};

	template <typename T>
	using soundacoustics = Sound_Acoustics<T>;
}