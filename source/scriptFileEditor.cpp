#include "pch.h"
#include "scriptFileEditor.h"

void scriptFileEditor::menuFileEdits(std::string menuFile) {
	fileSystemTools::toTemp();
	// Decompress file
	if (menuFile == "2593.unk8") {
		int batch_decompress = system("..\\..\\Tools\\xenopack.exe -u 2593.unk8");
	}
	if (menuFile == "3958.unk8") {
		int batch_decompress = system("..\\..\\Tools\\xenopack.exe -u 3958.unk8");
	}
	// Copy files
	std::filesystem::current_path("..\\");
	if (menuFile == "2593.unk8") {
		std::filesystem::copy("script_subfiles\\2593", "temp", std::filesystem::copy_options::update_existing);
	}
	if (menuFile == "3958.unk8") {
		std::filesystem::copy("script_subfiles\\3958", "temp", std::filesystem::copy_options::update_existing);
	}
	// Recompress file
	fileSystemTools::toTemp();
	if (menuFile == "2593.unk8") {
		int batch_recompress = system("..\\..\\Tools\\xenopack.exe -p 2593.unk8");
	}
	if (menuFile == "3958.unk8") {
		int batch_recompress = system("..\\..\\Tools\\xenopack.exe -p 3958.unk8");
	}
	gameFileTools::removeMenuDecomp();
}