#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Electric_Current : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::current_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			CURRENT_ENUM source_unit,
			CURRENT_ENUM target_unit)
		{
			const double src_a = Current_To_Amperes(source_unit);
			const double dst_a = Current_To_Amperes(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_a) / dst_a);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double Current_To_Amperes(CURRENT_ENUM unit)
		{
			switch (unit)
			{
			case CURRENT_ENUM::NANOAMPERES:  return 1e-9;
			case CURRENT_ENUM::MICROAMPERES: return 1e-6;
			case CURRENT_ENUM::MILLIAMPERES: return 1e-3;
			case CURRENT_ENUM::AMPERES:      return 1.0;
			case CURRENT_ENUM::KILOAMPERES:  return 1000.0;
			default:
				throw std::invalid_argument("Invalid electrical current unit.");
			}
		}

		static constexpr const char* Unit_Symbol(CURRENT_ENUM unit)
		{
			switch (unit)
			{
			case CURRENT_ENUM::NANOAMPERES:  return "nA";
			case CURRENT_ENUM::MICROAMPERES: return "uA";
			case CURRENT_ENUM::MILLIAMPERES: return "mA";
			case CURRENT_ENUM::AMPERES:      return "A";
			case CURRENT_ENUM::KILOAMPERES:  return "kA";
			default:
				throw std::invalid_argument("Invalid electrical current unit.");
			}
		}
	};
}