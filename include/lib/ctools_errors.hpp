#pragma once
#ifndef CMEI_CTOOLS_ERRORS_HPP
#define CMEI_CTOOLS_ERRORS_HPP
#ifndef CMEI_CTOOLS_HPP
    #pragma message("(C) Copyright CMei Projects 2026.")
#endif
namespace ctools
{
    enum class errors : unsigned int
	{
		SUCCESS = 0x0,
		GENERAL = 0x1,
		NULLPTR_ERR = 0x2,
		FILE_IO = 0x3,
		OUT_OF_MEM = 0x4,
		INVALID_OPERATION = 0x5,
		SEGFAULT = 0x6,
		TLE = 0x7,
		UNDEFINE = 0x8,
		INVALID_TYPE = 0x9,
		RE = 0xA,
		ABORTED = 0xB,
		OOB = 0xC,
		TERMINATED = 0xD,
		INVALID_VALUE = 0xE,
		CATAST_FAILURE = 0xF,
		ACCIDENTAL_DATA = 0x10,
		ENV_UNAPPLICABLE = 0x11
	};
}
#endif