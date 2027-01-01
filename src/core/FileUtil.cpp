#include "core/FileUtil.h"

#include <fstream>
#include <stdexcept>

namespace oc4
{
	std::vector<std::byte> readWholeFile(const std::filesystem::path& path)
	{
		std::ifstream in(path, std::ios::binary | std::ios::ate);
		if (!in)
			throw std::runtime_error("cannot open " + path.string());
		const auto size = static_cast<size_t>(in.tellg());
		std::vector<std::byte> data(size);
		in.seekg(0);
		in.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(size));
		if (!in)
			throw std::runtime_error("cannot read " + path.string());
		return data;
	}

	std::string toLowerAscii(std::string s)
	{
		for (char& c : s)
			if (c >= 'A' && c <= 'Z')
				c = static_cast<char>(c - 'A' + 'a');
		return s;
	}

	std::filesystem::path caseMatchedPath(const std::filesystem::path& path)
	{
		namespace fs = std::filesystem;
		std::error_code ec;
		if (fs::exists(path, ec))
			return path;
		fs::path result = path.has_root_path() ? path.root_path() : fs::path(".");
		for (const fs::path& part : path.relative_path())
		{
			if (fs::exists(result / part, ec))
			{
				result /= part;
				continue;
			}
			const std::string name = toLowerAscii(utf8Path(part));
			fs::path match;
			for (fs::directory_iterator it(result, ec), end; it != end && !ec; it.increment(ec))
			{
				const fs::path file = it->path().filename();
				if (toLowerAscii(utf8Path(file)) == name && (match.empty() || file < match))
					match = file;
			}
			if (match.empty())
				return {};
			result /= match;
		}
		return result;
	}

	std::string utf8Path(const std::filesystem::path& path)
	{
		const std::u8string s = path.u8string();
		return std::string(s.begin(), s.end());
	}

	std::filesystem::path pathFromUtf8(const std::string& text)
	{
		return std::filesystem::path(std::u8string(text.begin(), text.end()));
	}

	std::string utf8GenericPath(const std::filesystem::path& path)
	{
		const std::u8string s = path.generic_u8string();
		return std::string(s.begin(), s.end());
	}
}
