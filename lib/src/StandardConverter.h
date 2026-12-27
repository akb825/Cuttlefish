/*
 * Copyright 2017-2023 Aaron Barany
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

#pragma once

#include <cuttlefish/Config.h>

#include "Converter.h"
#include "HalfFloat.h"
#include "Shared.h"
#include <cuttlefish/Color.h>
#include <algorithm>
#include <cassert>
#include <cmath>
#include <limits>

#if CUTTLEFISH_GCC
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wconversion"
#endif

#include <glm/gtc/packing.hpp>

#if CUTTLEFISH_GCC
#pragma GCC diagnostic pop
#endif

namespace cuttlefish
{

inline unsigned int roundUNorm(float value, float scale)
{
	// Matches std::round(clamp(value, 0.0f, 1.0f)*scale) for finite scale <= 2^23 - 1
	// without the round-up error of (0.49999997f + 0.5f) in round-to-nearest-even.
	const float scaled = clamp(value, 0.0f, 1.0f)*scale;
	const unsigned int trunc = static_cast<unsigned int>(scaled);
	return trunc + (scaled - static_cast<float>(trunc) >= 0.5f ? 1u : 0u);
}

inline int roundSNorm(float value, float scale)
{
	// Matches std::round(clamp(value, -1.0f, 1.0f)*scale) for finite scale <= 2^23 - 1.
	const float scaled = clamp(value, -1.0f, 1.0f)*scale;
	const int trunc = static_cast<int>(scaled);
	const float frac = scaled - static_cast<float>(trunc);
	return trunc + static_cast<int>(frac >= 0.5f) - static_cast<int>(frac <= -0.5f);
}

inline unsigned int roundClampedUInt(float value, float maxVal)
{
	// Matches std::round(clamp(value, 0.0f, maxVal)) for finite maxVal <= 2^23 - 1.
	const float clamped = clamp(value, 0.0f, maxVal);
	const unsigned int trunc = static_cast<unsigned int>(clamped);
	return trunc + (clamped - static_cast<float>(trunc) >= 0.5f ? 1u : 0u);
}

template <typename T, unsigned int C>
class StandardConverter : public Converter
{
public:
	static const unsigned int batchSize = 32;

	explicit StandardConverter(const Image& image)
		: Converter(image)
	{
		data().resize(image.width()*image.height()*sizeof(T)*C);
	}

	unsigned int jobsX() const override
	{
		// Only give jobs in 1 dimension to guarantee minimum alignment for multithreading.
		return (image().width()*image().height() + batchSize - 1)/batchSize;
	}

	unsigned int jobsY() const override
	{
		return 1;
	}

protected:
	template <typename PixelType, typename Func>
	void forEachBatchRow(unsigned int x, Func&& func)
	{
		const unsigned int width = image().width();
		const unsigned int height = image().height();
		const unsigned int start = x*batchSize;
		unsigned int row = start/width;
		unsigned int col = start%width;
		unsigned int remaining = batchSize;
		T* curData = reinterpret_cast<T*>(data().data()) + start*C;
		while (remaining > 0 && row < height)
		{
			const unsigned int count = std::min(remaining, width - col);
			const PixelType* scanline =
				reinterpret_cast<const PixelType*>(image().scanline(row)) + col;
			func(curData, scanline, count);
			curData += count*C;
			remaining -= count;
			col = 0;
			++row;
		}
	}
};

template <typename T, unsigned int C>
class UNormConverter : public StandardConverter<T, C>
{
public:
	using StandardConverter<T, C>::batchSize;
	using typename Converter::ThreadData;
	using Converter::data;
	using Converter::image;

	explicit UNormConverter(const Image& image)
		: StandardConverter<T, C>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override
	{
		const T maxVal = std::numeric_limits<T>::max();
		this->template forEachBatchRow<ColorRGBAf>(x,
			[maxVal](T* curData, const ColorRGBAf* scanline, unsigned int count)
		{
			const float* src = reinterpret_cast<const float*>(scanline);
			const float maxValF = static_cast<float>(maxVal);
			for (unsigned int i = 0; i < count; ++i)
			{
				for (unsigned int c = 0; c < C; ++c)
				{
					if (sizeof(T) <= 2)
						curData[i*C + c] = static_cast<T>(roundUNorm(src[i*4 + c], maxValF));
					else
					{
						curData[i*C + c] = static_cast<T>(
							std::round(clamp(src[i*4 + c], 0.0f, 1.0f)*maxValF));
					}
				}
			}
		});
	}
};

template <typename T, unsigned int C>
class SNormConverter : public StandardConverter<T, C>
{
public:
	using StandardConverter<T, C>::batchSize;
	using typename Converter::ThreadData;
	using Converter::data;
	using Converter::image;

	explicit SNormConverter(const Image& image)
		: StandardConverter<T, C>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override
	{
		const T maxVal = std::numeric_limits<T>::max();
		this->template forEachBatchRow<ColorRGBAf>(x,
			[maxVal](T* curData, const ColorRGBAf* scanline, unsigned int count)
		{
			const float* src = reinterpret_cast<const float*>(scanline);
			const float maxValF = static_cast<float>(maxVal);
			for (unsigned int i = 0; i < count; ++i)
			{
				for (unsigned int c = 0; c < C; ++c)
				{
					if (sizeof(T) <= 2)
						curData[i*C + c] = static_cast<T>(roundSNorm(src[i*4 + c], maxValF));
					else
					{
						curData[i*C + c] = static_cast<T>(
							std::round(clamp(src[i*4 + c], -1.0f, 1.0f)*maxValF));
					}
				}
			}
		});
	}
};

template <typename T, unsigned int C>
class IntConverter : public StandardConverter<T, C>
{
public:
	using StandardConverter<T, C>::batchSize;
	using typename Converter::ThreadData;
	using Converter::data;
	using Converter::image;

	explicit IntConverter(const Image& image)
		: StandardConverter<T, C>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override
	{
		const float minVal = static_cast<float>(std::numeric_limits<T>::min());
		const float maxVal = static_cast<float>(std::numeric_limits<T>::max());

		this->template forEachBatchRow<ColorRGBAf>(x,
			[minVal, maxVal](T* curData, const ColorRGBAf* scanline, unsigned int count)
		{
			const float* src = reinterpret_cast<const float*>(scanline);
			for (unsigned int i = 0; i < count; ++i)
			{
				for (unsigned int c = 0; c < C; ++c)
				{
					curData[i*C + c] = static_cast<T>(
						std::round(clamp(src[i*4 + c], minVal, maxVal)));
				}
			}
		});
	}
};

template <unsigned int C>
class FloatConverter : public StandardConverter<float, C>
{
public:
	using StandardConverter<float, C>::batchSize;
	using typename Converter::ThreadData;
	using Converter::data;
	using Converter::image;

	explicit FloatConverter(const Image& image)
		: StandardConverter<float, C>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override
	{
		this->template forEachBatchRow<ColorRGBAf>(x,
			[](float* curData, const ColorRGBAf* scanline, unsigned int count)
		{
			const float* src = reinterpret_cast<const float*>(scanline);
			for (unsigned int i = 0; i < count; ++i)
			{
				for (unsigned int c = 0; c < C; ++c)
					curData[i*C + c] = src[i*4 + c];
			}
		});
	}
};

template <unsigned int C>
class HalfConverter : public StandardConverter<std::uint16_t, C>
{
public:
	using StandardConverter<std::uint16_t, C>::batchSize;
	using typename Converter::ThreadData;
	using Converter::data;
	using Converter::image;

	explicit HalfConverter(const Image& image)
		: StandardConverter<std::uint16_t, C>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override
	{
		if (hasHardwareHalfFloat)
			processHardware(x);
		else
		{
			this->template forEachBatchRow<ColorRGBAf>(x,
				[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
			{
				const float* src = reinterpret_cast<const float*>(scanline);
				for (unsigned int i = 0; i < count; ++i)
				{
					for (unsigned int c = 0; c < C; ++c)
						curData[i*C + c] = glm::packHalf(glm::vec1(src[i*4 + c])).x;
				}
			});
		}
	}

private:
	void processHardware(unsigned int x);
};

CUTTLEFISH_START_HALF_FLOAT()

template <unsigned int C>
void HalfConverter<C>::processHardware(unsigned int x)
{
	const unsigned int width = image().width();
	const unsigned int height = image().height();
	const unsigned int start = x*batchSize;
	unsigned int row = start/width;
	unsigned int col = start%width;
	unsigned int remaining = batchSize;
	std::uint16_t* curData = reinterpret_cast<std::uint16_t*>(data().data()) + start*C;
	while (remaining > 0 && row < height)
	{
		const unsigned int count = std::min(remaining, width - col);
		const float* scanline = reinterpret_cast<const float*>(image().scanline(row)) + col*4;
		for (unsigned int i = 0; i < count; ++i)
		{
			switch (C)
			{
				case 1:
					packHardwareHalfFloat1(curData + i*C, scanline + i*4);
					break;
				case 2:
					packHardwareHalfFloat2(curData + i*C, scanline + i*4);
					break;
				case 3:
					packHardwareHalfFloat3(curData + i*C, scanline + i*4);
					break;
				case 4:
					packHardwareHalfFloat4(curData + i*C, scanline + i*4);
					break;
				default:
					assert(false);
			}
		}
		curData += count*C;
		remaining -= count;
		col = 0;
		++row;
	}
}

CUTTLEFISH_END_HALF_FLOAT()

class R4G4Converter : public StandardConverter<std::uint8_t, 1>
{
public:
	explicit R4G4Converter(const Image& image)
		: StandardConverter<std::uint8_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class R4G4B4A4Converter : public StandardConverter<std::uint16_t, 1>
{
public:
	explicit R4G4B4A4Converter(const Image& image)
		: StandardConverter<std::uint16_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class B4G4R4A4Converter : public StandardConverter<std::uint16_t, 1>
{
public:
	explicit B4G4R4A4Converter(const Image& image)
		: StandardConverter<std::uint16_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class A4R4G4B4Converter : public StandardConverter<std::uint16_t, 1>
{
public:
	explicit A4R4G4B4Converter(const Image& image)
		: StandardConverter<std::uint16_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class R5G6B5Converter : public StandardConverter<std::uint16_t, 1>
{
public:
	explicit R5G6B5Converter(const Image& image)
		: StandardConverter<std::uint16_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class B5G6R5Converter : public StandardConverter<std::uint16_t, 1>
{
public:
	explicit B5G6R5Converter(const Image& image)
		: StandardConverter<std::uint16_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class R5G5B5A1Converter : public StandardConverter<std::uint16_t, 1>
{
public:
	explicit R5G5B5A1Converter(const Image& image)
		: StandardConverter<std::uint16_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class B5G5R5A1Converter : public StandardConverter<std::uint16_t, 1>
{
public:
	explicit B5G5R5A1Converter(const Image& image)
		: StandardConverter<std::uint16_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class A1R5G5B5Converter : public StandardConverter<std::uint16_t, 1>
{
public:
	explicit A1R5G5B5Converter(const Image& image)
		: StandardConverter<std::uint16_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class B8G8R8Converter : public StandardConverter<std::uint8_t, 3>
{
public:
	explicit B8G8R8Converter(const Image& image)
		: StandardConverter<std::uint8_t, 3>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class B8G8R8A8Converter : public StandardConverter<std::uint8_t, 4>
{
public:
	explicit B8G8R8A8Converter(const Image& image)
		: StandardConverter<std::uint8_t, 4>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class A8B8G8R8Converter : public StandardConverter<std::uint8_t, 4>
{
public:
	explicit A8B8G8R8Converter(const Image& image)
		: StandardConverter<std::uint8_t, 4>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class A2R10G10B10UNormConverter : public StandardConverter<std::uint32_t, 1>
{
public:
	explicit A2R10G10B10UNormConverter(const Image& image)
		: StandardConverter<std::uint32_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class A2R10G10B10UIntConverter : public StandardConverter<std::uint32_t, 1>
{
public:
	explicit A2R10G10B10UIntConverter(const Image& image)
		: StandardConverter<std::uint32_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class A2B10G10R10UNormConverter : public StandardConverter<std::uint32_t, 1>
{
public:
	explicit A2B10G10R10UNormConverter(const Image& image)
		: StandardConverter<std::uint32_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class A2B10G10R10UIntConverter : public StandardConverter<std::uint32_t, 1>
{
public:
	explicit A2B10G10R10UIntConverter(const Image& image)
		: StandardConverter<std::uint32_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class B10R11R11UFloatConverter : public StandardConverter<std::uint32_t, 1>
{
public:
	explicit B10R11R11UFloatConverter(const Image& image)
		: StandardConverter<std::uint32_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

class E5B9G9R9UFloatConverter : public StandardConverter<std::uint32_t, 1>
{
public:
	explicit E5B9G9R9UFloatConverter(const Image& image)
		: StandardConverter<std::uint32_t, 1>(image)
	{
	}

	void process(unsigned int x, unsigned int, ThreadData*) override;
};

} // namespace cuttlefish
