#pragma once

std::string get_exe_path();
std::string dirname_of(const std::string& path);
std::string join_path(const std::string& a, const std::string& b);
std::string parent_n(const std::string& path, int n);