#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Voltages : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, VOLTAGE_ENUM source_unit, VOLTAGE_ENUM target_unit)
		{
			const double src_v = Voltage_To_Volts(source_unit);
			const double dst_v = Voltage_To_Volts(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_v) / dst_v);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double Voltage_To_Volts(VOLTAGE_ENUM unit)
		{
			switch (unit)
			{
			case VOLTAGE_ENUM::MICROVOLTS: return 1e-6;
			case VOLTAGE_ENUM::MILLIVOLTS: return 1e-3;
			case VOLTAGE_ENUM::VOLTS:      return 1.0;
			case VOLTAGE_ENUM::KILOVOLTS:  return 1000.0;
			case VOLTAGE_ENUM::MEGAVOLTS:  return 1000000.0;
			default:
				throw std::invalid_argument("Invalid voltage unit.");
			}
		}

		static constexpr const char* Unit_Symbol(VOLTAGE_ENUM unit)
		{
			switch (unit)
			{
			case VOLTAGE_ENUM::MICROVOLTS: return "uV";
			case VOLTAGE_ENUM::MILLIVOLTS: return "mV";
			case VOLTAGE_ENUM::VOLTS:      return "V";
			case VOLTAGE_ENUM::KILOVOLTS:  return "kV";
			case VOLTAGE_ENUM::MEGAVOLTS:  return "MV";
			default:
				throw std::invalid_argument("Invalid voltage unit.");
			}
		}
	};

	template <typename T>
	using voltage = Voltages<T>;
}