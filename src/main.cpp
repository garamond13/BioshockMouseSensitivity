#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>

#include <Shlobj.h>

// std
#include <filesystem>
#include <fstream>
#include <iostream>

namespace
{
	// Add,
	// |set Engine.PlayerInput MouseAccelThreshold 0.0|set Engine.PlayerInput MouseSmoothingMode 0
	// To lines,
	// Aliases[2]=(Command="Axis aBaseY SpeedBase=1.0 Speed=+1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved",Alias=MoveForward)
	// Aliases[3]=(Command="Axis aBaseY SpeedBase=1.0 Speed=-1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved",Alias=MoveBackward)
	// Aliases[4]=(Command="Axis aStrafe SpeedBase=1.0 Speed=-1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved",Alias=StrafeLeft)
	// Aliases[5]=(Command="Axis aStrafe SpeedBase=1.0 Speed=+1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved",Alias=StrafeRight)
	bool disable_mouse_acceleration(std::filesystem::path user_ini)
	{
		std::ifstream ifile(user_ini);
		if (!ifile.is_open()) {
			std::cerr << "ERROR: Faild to open " << user_ini.string() << "!\n";
			return false;
		}
		std::vector<std::string> lines;
		std::string line;
		int result = 4;

		// Read lines.
		while (std::getline(ifile, line)) {
			if (!line.rfind("Aliases[2]=(Command=\"Axis aBaseY SpeedBase=1.0 Speed=+1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved\",Alias=MoveForward)", 0)) {
				line = "Aliases[2]=(Command=\"Axis aBaseY SpeedBase=1.0 Speed=+1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved|set Engine.PlayerInput MouseAccelThreshold 0.0|set Engine.PlayerInput MouseSmoothingMode 0\",Alias=MoveForward)";
				--result;
			}
			else if (!line.rfind("Aliases[3]=(Command=\"Axis aBaseY SpeedBase=1.0 Speed=-1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved\",Alias=MoveBackward)", 0)) {
				line = "Aliases[3]=(Command=\"Axis aBaseY SpeedBase=1.0 Speed=-1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved|set Engine.PlayerInput MouseAccelThreshold 0.0|set Engine.PlayerInput MouseSmoothingMode 0\",Alias=MoveBackward)";
				--result;
			}
			else if (!line.rfind("Aliases[4]=(Command=\"Axis aStrafe SpeedBase=1.0 Speed=-1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved\",Alias=StrafeLeft)", 0)) {
				line = "Aliases[4]=(Command=\"Axis aStrafe SpeedBase=1.0 Speed=-1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved|set Engine.PlayerInput MouseAccelThreshold 0.0|set Engine.PlayerInput MouseSmoothingMode 0\",Alias=StrafeLeft)";
				--result;
			}
			else if (!line.rfind("Aliases[5]=(Command=\"Axis aStrafe SpeedBase=1.0 Speed=+1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved\",Alias=StrafeRight)", 0)) {
				line = "Aliases[5]=(Command=\"Axis aStrafe SpeedBase=1.0 Speed=+1200.0|HACK_TriggerEffectEvent PlayerMoved|onRelease HACK_UnTriggerEffectEvent PlayerMoved|set Engine.PlayerInput MouseAccelThreshold 0.0|set Engine.PlayerInput MouseSmoothingMode 0\",Alias=StrafeRight)";
				--result;
			}
			lines.push_back(line);
		}

		ifile.close();
		if (!result) {
			std::cout << "Successfully disabled mouse acceleration.\n";
		}
		else {
			std::cout << "Failed to disable mouse acceleration, already disabled or modified in other way.\n";
		}

		// Write lines.
		std::ofstream ofile(user_ini);
		for (const auto& line : lines) {
			ofile << line << '\n';
		}

		return true;
	}

	// Change value on lines,
	// MouseX=IF_MOUSE_LOOK_ENABLED Count bXAxis | IF_MOUSE_LOOK_ENABLED Axis aMouseX Speed=2500.0
	// MouseY=IF_MOUSE_LOOK_ENABLED Count bYAxis | IF_MOUSE_LOOK_ENABLED Axis aMouseY Speed=2500.0
	// [MovementOnly]
	// MouseX=Count bXAxis | Axis aMouseX Speed=2500.0
	// MouseY=Count bYAxis | Axis aMouseY Speed=2500.0
	bool set_mouse_sensitivity(std::filesystem::path user_ini, float sensitivity)
	{
		std::ifstream ifile(user_ini);
		if (!ifile.is_open()) {
			std::cerr << "ERROR: Faild to open " << user_ini.string() << "!\n";
			return false;
		}
		std::vector<std::string> lines;
		std::string line;
		const auto sensitivity_str = std::to_string(sensitivity);
		bool is_movement_only_header = false;

		// Keys.
		const std::string key0 = "MouseX=IF_MOUSE_LOOK_ENABLED Count bXAxis | IF_MOUSE_LOOK_ENABLED Axis aMouseX Speed=";
		const std::string key1 = "MouseY=IF_MOUSE_LOOK_ENABLED Count bYAxis | IF_MOUSE_LOOK_ENABLED Axis aMouseY Speed=";
		const std::string key2 = "MouseX=Count bXAxis | Axis aMouseX Speed=";
		const std::string key3 = "MouseY=Count bYAxis | Axis aMouseY Speed=";

		// Read lines.
		while (std::getline(ifile, line)) {
			if (!line.rfind(key0, 0)) {
				line = key0 + sensitivity_str;
			}
			else if (!line.rfind(key1, 0)) {
				line = key1 + sensitivity_str;
			}
			else if (!line.rfind("[MovementOnly]", 0)) {
				is_movement_only_header = true;
			}
			if (is_movement_only_header) {
				if (!line.rfind(key2, 0)) {
					line = key2 + sensitivity_str;
				}
				else if (!line.rfind(key3, 0)) {
					line = key3 + sensitivity_str;
					is_movement_only_header = false;
				}
			}
			lines.push_back(line);
		}

		ifile.close();

		// Write lines.
		std::ofstream ofile(user_ini);
		for (const auto& line : lines) {
			ofile << line << '\n';
		}

		return true;
	}

	int on_error()
	{
		system("pause");
		return 1;
	}
}

int main()
{
	std::cout << "BioshockMouseSensitivity " << "v1.0.0" << "\n";

	// Get %APPDATA%
	PWSTR known_folder_path;
	auto hr = SHGetKnownFolderPath(FOLDERID_RoamingAppData, KF_FLAG_DEFAULT, nullptr, &known_folder_path);
	if (FAILED(hr)) {
		std::cerr << "ERROR: Faild to get RoamingAppData path!\n";
		CoTaskMemFree(known_folder_path);
		return on_error();
	}

	// Set path to %APPDATA%\Bioshock\User.ini
	std::filesystem::path path = known_folder_path;
	CoTaskMemFree(known_folder_path);
	path /= L"Bioshock\\User.ini";

	if (!std::filesystem::exists(path)) {
		std::cerr << "ERROR: " << path.string() << " doesn't exist!\n";
		return on_error();
	}
	const auto file_attributes = GetFileAttributesW(path.c_str());
	if (file_attributes != INVALID_FILE_ATTRIBUTES && file_attributes & FILE_ATTRIBUTE_READONLY) {
		std::cerr << "ERROR: " << path.string() << " is read only!\n";
		return on_error();
	}

	// Disable mouse acceleration.
	std::cout << "Disable mouse acceleration (y/n):\n";
	while (true) {
		std::string input;
		std::cin >> input;
		if (input == "y" || input == "Y") {
			if (!disable_mouse_acceleration(path)) {
				return on_error();
			}
			break;
		}
		if (input == "n" || input == "N") {
			break;
		}
	}

	// Set mouse sensitivity.
	std::cout << "Set mouse sensitivity (default 2500.0):\n";
	float mouse_sensitivity = 2500.0f;
	std::cin >> mouse_sensitivity;
	if (!set_mouse_sensitivity(path, mouse_sensitivity)) {
		return on_error();
	}

	system("pause");
	return 0;
}