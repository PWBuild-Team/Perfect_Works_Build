#pragma once
#include "Window.h"
#include <shellapi.h>
#include <commdlg.h>
#include <iostream>
#include <filesystem>
#include <fstream> 
#include <sstream>
#include <string>
#include <bitset>
#include "pch.h"


class romFinder
{
	// Global methods
public:
	static void browseFiles();
	static void searchCD(std::string path);
	static void setPathText(std::string path, int num);
	static void romErrorMsg();
	static void findDiscNum(std::string path);
	static bool getFound();
	static int getDisc();
	static int checksumCalc(std::string path);

	// Private variables
private:
	std::string name;

	// Global variables
public:
	inline static OPENFILENAMEA ofn;
	inline static bool xenoFound = false;
	inline static bool discFound1 = false;
	inline static bool discFound2 = false;
	inline static int discNum = 0;
	inline static int fileSize = 0;
	inline static unsigned char discOneCS[] = "110ece1c6b0fdcd443df340fa7db30f4";
	inline static unsigned char discTwoCS[] = "f942f416066a6473226b21a1504416f3";
	// Consider dumps that omit the 2-second (150 sector) postgap at the end of the disc
	inline static const int postgapBytes = 150 * 2352;
	inline static bool padDisc1 = false;
	inline static bool padDisc2 = false;
	inline static unsigned char buffer;
};

