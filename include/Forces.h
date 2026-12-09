#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Forces : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::force_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			FORCE_ENUM source_unit,
			FORCE_ENUM target_unit)
		{
			const double src_n = Force_To_Newtons(source_unit);
			const double dst_n = Force_To_Newtons(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_n) / dst_n);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double LBF_IN_N = 4.4482216152605;
		static constexpr double KGF_IN_N = 9.80665;

		static constexpr double Force_To_Newtons(FORCE_ENUM unit)
		{
			switch (unit)
			{
			case FORCE_ENUM::MICRONEWTONS: return 1e-6;
			case FORCE_ENUM::MILLINEWTONS: return 1e-3;
			case FORCE_ENUM::NEWTONS:      return 1.0;
			case FORCE_ENUM::KILONEWTONS:  return 1000.0;
			case FORCE_ENUM::MEGANEWTONS:  return 1e6;
			case FORCE_ENUM::DYNES:        return 1e-5;
			case FORCE_ENUM::POUND_FORCE:  return LBF_IN_N;
			case FORCE_ENUM::KILOGRAM_FORCE: return KGF_IN_N;
			case FORCE_ENUM::OUNCE_FORCE:  return LBF_IN_N / 16.0;
			default:
				throw std::invalid_argument("Invalid force unit.");
			}
		}

		static constexpr const char* Unit_Symbol(FORCE_ENUM unit)
		{
			switch (unit)
			{
			case FORCE_ENUM::MICRONEWTONS:   return "uN";
			case FORCE_ENUM::MILLINEWTONS:   return "mN";
			case FORCE_ENUM::NEWTONS:        return "N";
			case FORCE_ENUM::KILONEWTONS:    return "kN";
			case FORCE_ENUM::MEGANEWTONS:    return "MN";
			case FORCE_ENUM::DYNES:          return "dyn";
			case FORCE_ENUM::POUND_FORCE:    return "lbf";
			case FORCE_ENUM::KILOGRAM_FORCE: return "kgf";
			case FORCE_ENUM::OUNCE_FORCE:    return "ozf";
			default:
				throw std::invalid_argument("Invalid force unit.");
			}
		}
	};
}