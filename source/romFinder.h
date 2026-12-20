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
	static bool getFound();
	static int getDisc();
	static int checksumCalc(std::string path);
	static std::string makeMD5(unsigned char* md, long size);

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
	inline static std::string discOneCS = "110ece1c6b0fdcd443df340fa7db30f4";
	inline static std::string discTwoCS = "f942f416066a6473226b21a1504416f3";
};

