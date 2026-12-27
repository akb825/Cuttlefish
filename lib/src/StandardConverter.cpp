/*
 * Copyright 2017 Aaron Barany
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

#include "StandardConverter.h"

namespace cuttlefish
{

void R4G4Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint8_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint8_t>(roundUNorm(scanline[i].r, 0xF)) & 0xF;
			auto g = static_cast<std::uint8_t>(roundUNorm(scanline[i].g, 0xF)) & 0xF;
			curData[i] = static_cast<std::uint8_t>(g | (r << 4));
		}
	});
}

void R4G4B4A4Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint16_t>(roundUNorm(scanline[i].r, 0xF)) & 0xF;
			auto g = static_cast<std::uint16_t>(roundUNorm(scanline[i].g, 0xF)) & 0xF;
			auto b = static_cast<std::uint16_t>(roundUNorm(scanline[i].b, 0xF)) & 0xF;
			auto a = static_cast<std::uint16_t>(roundUNorm(scanline[i].a, 0xF)) & 0xF;
			curData[i] = static_cast<std::uint16_t>(a | (b << 4) | (g << 8) | (r << 12));
		}
	});
}

void B4G4R4A4Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint16_t>(roundUNorm(scanline[i].r, 0xF)) & 0xF;
			auto g = static_cast<std::uint16_t>(roundUNorm(scanline[i].g, 0xF)) & 0xF;
			auto b = static_cast<std::uint16_t>(roundUNorm(scanline[i].b, 0xF)) & 0xF;
			auto a = static_cast<std::uint16_t>(roundUNorm(scanline[i].a, 0xF)) & 0xF;
			curData[i] = static_cast<std::uint16_t>(a | (r << 4) | (g << 8) | (b << 12));
		}
	});
}

void A4R4G4B4Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint16_t>(roundUNorm(scanline[i].r, 0xF)) & 0xF;
			auto g = static_cast<std::uint16_t>(roundUNorm(scanline[i].g, 0xF)) & 0xF;
			auto b = static_cast<std::uint16_t>(roundUNorm(scanline[i].b, 0xF)) & 0xF;
			auto a = static_cast<std::uint16_t>(roundUNorm(scanline[i].a, 0xF)) & 0xF;
			curData[i] = static_cast<std::uint16_t>(b | (g << 4) | (r << 8) | (a << 12));
		}
	});
}

void R5G6B5Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint16_t>(roundUNorm(scanline[i].r, 0x1F)) & 0x1F;
			auto g = static_cast<std::uint16_t>(roundUNorm(scanline[i].g, 0x3F)) & 0x3F;
			auto b = static_cast<std::uint16_t>(roundUNorm(scanline[i].b, 0x1F)) & 0x1F;
			curData[i] = static_cast<std::uint16_t>(b | (g << 5) | (r << 11));
		}
	});
}

void B5G6R5Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint16_t>(roundUNorm(scanline[i].r, 0x1F)) & 0x1F;
			auto g = static_cast<std::uint16_t>(roundUNorm(scanline[i].g, 0x3F)) & 0x3F;
			auto b = static_cast<std::uint16_t>(roundUNorm(scanline[i].b, 0x1F)) & 0x1F;
			curData[i] = static_cast<std::uint16_t>(r | (g << 5) | (b << 11));
		}
	});
}

void R5G5B5A1Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint16_t>(roundUNorm(scanline[i].r, 0x1F)) & 0x1F;
			auto g = static_cast<std::uint16_t>(roundUNorm(scanline[i].g, 0x1F)) & 0x1F;
			auto b = static_cast<std::uint16_t>(roundUNorm(scanline[i].b, 0x1F)) & 0x1F;
			auto a = static_cast<std::uint16_t>(roundUNorm(scanline[i].a, 1.0f));
			curData[i] = static_cast<std::uint16_t>(a | (b << 1) | (g << 6) | (r << 11));
		}
	});
}

void B5G5R5A1Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint16_t>(roundUNorm(scanline[i].r, 0x1F)) & 0x1F;
			auto g = static_cast<std::uint16_t>(roundUNorm(scanline[i].g, 0x1F)) & 0x1F;
			auto b = static_cast<std::uint16_t>(roundUNorm(scanline[i].b, 0x1F)) & 0x1F;
			auto a = static_cast<std::uint16_t>(roundUNorm(scanline[i].a, 1.0f));
			curData[i] = static_cast<std::uint16_t>(a | (r << 1) | (g << 6) | (b << 11));
		}
	});
}

void A1R5G5B5Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint16_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint16_t>(roundUNorm(scanline[i].r, 0x1F)) & 0x1F;
			auto g = static_cast<std::uint16_t>(roundUNorm(scanline[i].g, 0x1F)) & 0x1F;
			auto b = static_cast<std::uint16_t>(roundUNorm(scanline[i].b, 0x1F)) & 0x1F;
			auto a = static_cast<std::uint16_t>(roundUNorm(scanline[i].a, 1.0f));
			curData[i] = static_cast<std::uint16_t>(b | (g << 5) | (r << 10) | (a << 15));
		}
	});
}

void B8G8R8Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint8_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			curData[i*3] = static_cast<std::uint8_t>(roundUNorm(scanline[i].b, 0xFF));
			curData[i*3 + 1] = static_cast<std::uint8_t>(roundUNorm(scanline[i].g, 0xFF));
			curData[i*3 + 2] = static_cast<std::uint8_t>(roundUNorm(scanline[i].r, 0xFF));
		}
	});
}

void B8G8R8A8Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint8_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			curData[i*4] = static_cast<std::uint8_t>(roundUNorm(scanline[i].b, 0xFF));
			curData[i*4 + 1] = static_cast<std::uint8_t>(roundUNorm(scanline[i].g, 0xFF));
			curData[i*4 + 2] = static_cast<std::uint8_t>(roundUNorm(scanline[i].r, 0xFF));
			curData[i*4 + 3] = static_cast<std::uint8_t>(roundUNorm(scanline[i].a, 0xFF));
		}
	});
}

void A8B8G8R8Converter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint8_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			curData[i*4] = static_cast<std::uint8_t>(roundUNorm(scanline[i].a, 0xFF));
			curData[i*4 + 1] = static_cast<std::uint8_t>(roundUNorm(scanline[i].b, 0xFF));
			curData[i*4 + 2] = static_cast<std::uint8_t>(roundUNorm(scanline[i].g, 0xFF));
			curData[i*4 + 3] = static_cast<std::uint8_t>(roundUNorm(scanline[i].r, 0xFF));
		}
	});
}

void A2R10G10B10UNormConverter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint32_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint32_t>(roundUNorm(scanline[i].r, 0x3FF)) & 0x3FF;
			auto g = static_cast<std::uint32_t>(roundUNorm(scanline[i].g, 0x3FF)) & 0x3FF;
			auto b = static_cast<std::uint32_t>(roundUNorm(scanline[i].b, 0x3FF)) & 0x3FF;
			auto a = static_cast<std::uint32_t>(roundUNorm(scanline[i].a, 0x3)) & 0x3;
			curData[i] = static_cast<std::uint32_t>(b | (g << 10) | (r << 20) | (a << 30));
		}
	});
}

void A2R10G10B10UIntConverter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint32_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint32_t>(roundClampedUInt(scanline[i].r, 0x3FF));
			auto g = static_cast<std::uint32_t>(roundClampedUInt(scanline[i].g, 0x3FF));
			auto b = static_cast<std::uint32_t>(roundClampedUInt(scanline[i].b, 0x3FF));
			auto a = static_cast<std::uint32_t>(roundClampedUInt(scanline[i].a, 0x3));
			curData[i] = static_cast<std::uint32_t>(b | (g << 10) | (r << 20) | (a << 30));
		}
	});
}

void A2B10G10R10UNormConverter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint32_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint32_t>(roundUNorm(scanline[i].r, 0x3FF)) & 0x3FF;
			auto g = static_cast<std::uint32_t>(roundUNorm(scanline[i].g, 0x3FF)) & 0x3FF;
			auto b = static_cast<std::uint32_t>(roundUNorm(scanline[i].b, 0x3FF)) & 0x3FF;
			auto a = static_cast<std::uint32_t>(roundUNorm(scanline[i].a, 0x3)) & 0x3;
			curData[i] = static_cast<std::uint32_t>(r | (g << 10) | (b << 20) | (a << 30));
		}
	});
}

void A2B10G10R10UIntConverter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint32_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
		{
			auto r = static_cast<std::uint32_t>(roundClampedUInt(scanline[i].r, 0x3FF));
			auto g = static_cast<std::uint32_t>(roundClampedUInt(scanline[i].g, 0x3FF));
			auto b = static_cast<std::uint32_t>(roundClampedUInt(scanline[i].b, 0x3FF));
			auto a = static_cast<std::uint32_t>(roundClampedUInt(scanline[i].a, 0x3));
			curData[i] = static_cast<std::uint32_t>(r | (g << 10) | (b << 20) | (a << 30));
		}
	});
}

void B10R11R11UFloatConverter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint32_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
			curData[i] = glm::packF2x11_1x10(*reinterpret_cast<const glm::vec3*>(scanline + i));
	});
}

void E5B9G9R9UFloatConverter::process(unsigned int x, unsigned int, ThreadData*)
{
	forEachBatchRow<ColorRGBAf>(x,
		[](std::uint32_t* curData, const ColorRGBAf* scanline, unsigned int count)
	{
		for (unsigned int i = 0; i < count; ++i)
			curData[i] = glm::packF3x9_E1x5(*reinterpret_cast<const glm::vec3*>(scanline + i));
	});
}

} // namespace cuttlefish
