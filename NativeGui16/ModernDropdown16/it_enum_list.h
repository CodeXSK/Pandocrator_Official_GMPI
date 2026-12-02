#pragma once
#include <string>
enum class enum_entry_type {Normal, Separator, Break, SubMenu, SubMenuEnd};
struct enum_entry {int index; int value; std::wstring text; enum_entry_type getType() const {if(text.size()<4||text[0]!=text[1]||text[0]!=text[2]||text[0]!=text[3])return enum_entry_type::Normal;switch(text[0]){case L'-':return enum_entry_type::Separator;case L'|':return enum_entry_type::Break;case L'>':return enum_entry_type::SubMenu;case L'<':return enum_entry_type::SubMenuEnd;default:return enum_entry_type::Normal;}}};
