#pragma warning(disable : 4996)

#include "pch.h"
#include "romFinder.h"


void romFinder::browseFiles() {
	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = Window::winHwnd;
	ofn.lpstrFilter = "Bin File (*.bin)\0*.bin\0";
	ofn.Flags = OFN_DONTADDTORECENT | OFN_ENABLESIZING | OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
	ofn.nMaxFile = MAX_PATH;
	char szFile[MAX_PATH];
	ofn.lpstrFile = szFile;
	ofn.lpstrFile[0] = '\0';
	ofn.nFilterIndex = 1;
	if (GetOpenFileNameA(&ofn)) {
		std::string path = ofn.lpstrFile;
		Window::log_file << "Original ROM chosen: " << path << std::endl;
		Window::log_file << "Original ROM file size: " << std::filesystem::file_size(path) << " bytes" << std::endl;
		// Check for Xenogears bin files
		searchCD(path);
		SetWindowText(Window::winHwnd, Window::title);
		if (getFound()) {
			Window::log_file << "\"XENOGEARS\" has been found in the header. Determine disc number." << std::endl;
			Window::discNum = getDisc();
			if (discNum == 1 || discNum == 2) {
				setPathText(path, discNum);
			}
			else {
				romErrorMsg();
			}
			if (Window::pathFound1 || Window::pathFound2) {
				Window::checkboxLock();
			}
		}
		else {
			romErrorMsg();
		}
	}
}

void romFinder::setPathText(std::string path, int num) {
	if (num == 1) {
		Window::log_file << "Disc 1 found." << std::endl;
		Window::pathFound1 = true;
		Window::log_file << "Determine disc 1 path." << std::endl;
		Window::path1 = path;
	}
	else if (num == 2) {
		Window::log_file << "Disc 2 found." << std::endl;
		Window::pathFound2 = true;
		Window::log_file << "Determine disc 2 path." << std::endl;
		Window::path2 = path;
	}
	std::wstring wpath = std::wstring(path.begin(), path.end());
	LPCWSTR lpath = wpath.c_str();
	if (discNum == 1) {
		Window::log_file << "Put disc 1 path in path window." << std::endl;
		SetWindowText(Window::cd1path, lpath);
	}
	else if (discNum == 2) {
		Window::log_file << "Put disc 2 path in path window." << std::endl;
		SetWindowText(Window::cd2path, lpath);
	}
}

void romFinder::romErrorMsg() {
	Window::log_file << "The selected file is not a valid Xenogears ROM." << std::endl;
	MessageBox(Window::winHwnd, L"The selected file is not a valid Xenogears ROM.", L"Error", MB_ICONERROR);
}

void romFinder::searchCD(std::string path) {
	// Reinitialise variables
	xenoFound = false;
	discNum = 0;
	std::ifstream file;
	int byte = -1;
	// Verify checksum
	SetWindowText(Window::winHwnd, L"Verifying checksum...");
	discNum = checksumCalc(path);
}

bool romFinder::getFound() {
	return xenoFound;
}

int romFinder::getDisc() {
	return discNum;
}


int romFinder::checksumCalc(std::string path) {
	std::ifstream file(path, std::ios::in | std::ios::binary | std::ios::ate);
	if (!file.is_open()) {
		Window::log_file << "The selected file is already in use." << std::endl;
		MessageBox(Window::winHwnd, L"The selected file is already in use.", L"Error", MB_ICONERROR);
	}
	fileSize = std::filesystem::file_size(path);
	char *memBlock = new char[fileSize];
	file.seekg(0, std::ios::beg);
	file.read(memBlock, fileSize);
	file.close();
	unsigned char result[MD5_DIGEST_LENGTH];
	MD5((unsigned char*)memBlock, fileSize, result);
	delete[] memBlock;
	std::string hash = makeMD5(result, MD5_DIGEST_LENGTH);
	int num = 0;
	if (hash == discOneCS) {
		num = 1;
		xenoFound = true;
	}
	else if (hash == discTwoCS) {
		num = 2;
		xenoFound = true;
	}
	else {
		Window::log_file << "Checksum found does not match either Xenogears disc." << std::endl;
		xenoFound = false;
	}
	return num;
}

std::string romFinder::makeMD5(unsigned char* md, long size) {
	std::stringstream result;
	for (int i = 0; i < size; i++) {
		result << std::hex << std::setw(2) << std::setfill('0') << (int)md[i];
	}
	std::string fin = result.str();
	return fin;
}