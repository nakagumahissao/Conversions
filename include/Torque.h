#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Torque : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;

		static constexpr Results<T> Convert(T value, TORQUE_ENUM source_unit, TORQUE_ENUM target_unit)
		{
			const double src_nm = Torque_To_Nm(source_unit);
			const double dst_nm = Torque_To_Nm(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_nm) / dst_nm);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double LBF_IN_N = 0.45359237 * 9.80665;

		static constexpr double Torque_To_Nm(TORQUE_ENUM unit)
		{
			switch (unit)
			{
			case TORQUE_ENUM::NEWTON_METERS:         return 1.0;
			case TORQUE_ENUM::KILOGRAM_FORCE_METERS: return 9.80665;
			case TORQUE_ENUM::POUND_FORCE_FEET:      return LBF_IN_N * 0.3048;
			case TORQUE_ENUM::POUND_FORCE_INCHES:    return LBF_IN_N * 0.0254;
			default:
				throw std::invalid_argument("Invalid torque unit.");
			}
		}

		static constexpr const char* Unit_Symbol(TORQUE_ENUM unit)
		{
			switch (unit)
			{
			case TORQUE_ENUM::NEWTON_METERS:         return "N*m";
			case TORQUE_ENUM::KILOGRAM_FORCE_METERS: return "kgf*m";
			case TORQUE_ENUM::POUND_FORCE_FEET:      return "lbf*ft";
			case TORQUE_ENUM::POUND_FORCE_INCHES:    return "lbf*in";
			default:
				throw std::invalid_argument("Invalid torque unit.");
			}
		}
	};

	template <typename T>
	using torque = Torque<T>;
}