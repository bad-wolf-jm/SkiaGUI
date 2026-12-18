#pragma once

#include <list>
#include <string>

std::list<std::string> get_font_paths( std::wstring const &family_name, bool is_bold, bool is_italic );
