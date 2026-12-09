#pragma once

#include <stdexcept>
#include <type_traits>
#include "ConversionBase.h"
#include "Results.h"

namespace nakaguma::math::conversions
{
	template <typename T>
	class Digital_Data : public ConversionBase<T>
	{
		static_assert(std::is_arithmetic_v<T>, "T must be an arithmetic type.");

	public:
		using Base = ConversionBase<T>;
		using typename Base::data_size_enum;
		using Base::Convert;

		static constexpr Results<T> Convert(
			T value,
			DATA_SIZE_ENUM source_unit,
			DATA_SIZE_ENUM target_unit)
		{
			const double src_b = Data_To_Bits(source_unit);
			const double dst_b = Data_To_Bits(target_unit);

			const double converted = (source_unit == target_unit)
				? static_cast<double>(value)
				: ((static_cast<double>(value) * src_b) / dst_b);

			Results<T> results{};
			results.set_result(
				Unit_Symbol(source_unit),
				value,
				Unit_Symbol(target_unit),
				static_cast<T>(converted));

			return results;
		}

	private:
		static constexpr double Data_To_Bits(DATA_SIZE_ENUM unit)
		{
			switch (unit)
			{
			case DATA_SIZE_ENUM::BITS:         return 1.0;
			case DATA_SIZE_ENUM::BYTES:        return 8.0;
			case DATA_SIZE_ENUM::KILOBITS:     return 1000.0;
			case DATA_SIZE_ENUM::MEGABITS:     return 1e6;
			case DATA_SIZE_ENUM::GIGABITS:     return 1e9;
			case DATA_SIZE_ENUM::KILOBYTES_SI: return 8.0 * 1000.0;
			case DATA_SIZE_ENUM::MEGABYTES_SI: return 8.0 * 1e6;
			case DATA_SIZE_ENUM::GIGABYTES_SI: return 8.0 * 1e9;
			case DATA_SIZE_ENUM::TERABYTES_SI: return 8.0 * 1e12;
			case DATA_SIZE_ENUM::KIBIBYTES:    return 8.0 * 1024.0;
			case DATA_SIZE_ENUM::MEBIBYTES:    return 8.0 * 1024.0 * 1024.0;
			case DATA_SIZE_ENUM::GIBIBYTES:    return 8.0 * 1024.0 * 1024.0 * 1024.0;
			case DATA_SIZE_ENUM::TEBIBYTES:    return 8.0 * 1024.0 * 1024.0 * 1024.0 * 1024.0;
			default:
				throw std::invalid_argument("Invalid data size unit.");
			}
		}

		static constexpr const char* Unit_Symbol(DATA_SIZE_ENUM unit)
		{
			switch (unit)
			{
			case DATA_SIZE_ENUM::BITS:         return "b";
			case DATA_SIZE_ENUM::BYTES:        return "B";
			case DATA_SIZE_ENUM::KILOBITS:     return "kb";
			case DATA_SIZE_ENUM::MEGABITS:     return "Mb";
			case DATA_SIZE_ENUM::GIGABITS:     return "Gb";
			case DATA_SIZE_ENUM::KILOBYTES_SI: return "KB";
			case DATA_SIZE_ENUM::MEGABYTES_SI: return "MB";
			case DATA_SIZE_ENUM::GIGABYTES_SI: return "GB";
			case DATA_SIZE_ENUM::TERABYTES_SI: return "TB";
			case DATA_SIZE_ENUM::KIBIBYTES:    return "KiB";
			case DATA_SIZE_ENUM::MEBIBYTES:    return "MiB";
			case DATA_SIZE_ENUM::GIBIBYTES:    return "GiB";
			case DATA_SIZE_ENUM::TEBIBYTES:    return "TiB";
			default:
				throw std::invalid_argument("Invalid data size unit.");
			}
		}
	};
}