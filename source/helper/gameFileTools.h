#pragma once
#include <string>
#include "..\\pch.h"

class gameFileTools
{
	// Global methods
public:
	static std::string fileTrim(std::string file);
	static std::string musicfileTrim(std::string file);
	static void remove2614Decomp();
	static void removeMenuDecomp();
};

