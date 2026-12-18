#include "ScriptCompilationSystem.hpp"
#include "ESystemType.hpp"
#include "Paths.hpp"
#include "PluginBase.hpp"
#include "SourceRefRepository.hpp"
#include "Utils.hpp"

#include <fmt/format.h>
#include <fmt/std.h>
#include <fmt/xchar.h>
#include <spdlog/spdlog.h>

#include <filesystem>
#include <format>
#include <fstream>
#include <iterator>
#include <memory>
#include <mutex>
#include <ostream>
#include <string>
#include <utility>
#include <vector>

ScriptCompilationSystem::ScriptCompilationSystem(const Paths& aPaths)
    : m_paths(aPaths)
    , m_hasCustomBlob(false)
    , m_hasRedscriptBlob(false)
{
}

ESystemType ScriptCompilationSystem::GetType()
{
    return ESystemType::Script;
}

void ScriptCompilationSystem::Startup()
{
}

void ScriptCompilationSystem::Shutdown()
{
}

void ScriptCompilationSystem::Add(std::shared_ptr<PluginBase> aPlugin, std::filesystem::path aPath)
{
    std::scoped_lock _(m_mutex);
    m_scriptPaths.emplace(aPlugin, std::move(aPath));
}

void ScriptCompilationSystem::SetCustomBlob(const std::filesystem::path& aPath)
{
    m_customBlobPath = aPath;
    m_hasCustomBlob = true;
}

const std::filesystem::path& ScriptCompilationSystem::GetCustomBlob() const
{
    return m_customBlobPath;
}

bool ScriptCompilationSystem::HasCustomBlob() const
{
    return m_hasCustomBlob;
}

std::filesystem::path ScriptCompilationSystem::GetOriginalBlob() const
{
    auto originalBlobPath = m_paths.GetDefaultScriptsBlob();
    if (HasCustomBlob())
    {
        originalBlobPath = GetCustomBlob();
    }

    return originalBlobPath;
}

bool ScriptCompilationSystem::IsOriginalBlob(const std::filesystem::path& aPath) const
{
    auto originalBlobPath = GetOriginalBlob();

    std::error_code error;
    if (std::filesystem::equivalent(aPath, originalBlobPath, error))
    {
        return true;
    }

    if (!error)
    {
        return false;
    }

    return aPath.lexically_normal() == originalBlobPath.lexically_normal();
}

void ScriptCompilationSystem::SetRedscriptBlob(const std::filesystem::path& aPath)
{
    m_redscriptBlobPath = aPath;
    m_hasRedscriptBlob = true;
}

const std::filesystem::path& ScriptCompilationSystem::GetRedscriptBlob() const
{
    return m_redscriptBlobPath;
}

bool ScriptCompilationSystem::HasRedscriptBlob() const
{
    return m_hasRedscriptBlob;
}

bool ScriptCompilationSystem::IsRedscriptBlob(const std::filesystem::path& aPath) const
{
    if (!HasRedscriptBlob())
    {
        return false;
    }

    const auto redscriptBlobPath = GetRedscriptBlob();

    std::error_code error;
    if (std::filesystem::equivalent(aPath, redscriptBlobPath, error))
    {
        return true;
    }

    if (!error)
    {
        return false;
    }

    return aPath.lexically_normal() == redscriptBlobPath.lexically_normal();
}

void ScriptCompilationSystem::RegisterNeverRefType(std::string aType)
{
    m_neverRefTypes.emplace_back(std::move(aType));
}

const std::vector<std::string>& ScriptCompilationSystem::GetNeverRefTypes() const
{
    return m_neverRefTypes;
}

void ScriptCompilationSystem::RegisterMixedRefType(std::string aType)
{
    m_mixedRefTypes.emplace_back(std::move(aType));
}

const std::vector<std::string>& ScriptCompilationSystem::GetMixedRefTypes() const
{
    return m_mixedRefTypes;
}

bool ScriptCompilationSystem::Add(std::shared_ptr<PluginBase> aPlugin, const wchar_t* aPath)
{
    spdlog::trace(L"Adding path to script compilation: '{}'", aPath);
    auto resolvedPath = std::filesystem::path(aPath);
    if (resolvedPath.is_absolute())
    {
        if (std::filesystem::exists(resolvedPath))
        {
            spdlog::trace(L"Found absolute path: {}", resolvedPath.wstring().c_str());
            Add(aPlugin, resolvedPath);
            return true;
        }
        else
        {
            spdlog::error(L"Could not find absolute path: {}", resolvedPath.wstring().c_str());
            return false;
        }
    }
    else
    {
        resolvedPath = aPlugin->GetPath().parent_path() / aPath;
        if (std::filesystem::exists(resolvedPath))
        {
            spdlog::trace(L"Found path relative to plugin: {}", resolvedPath.wstring().c_str());
            Add(aPlugin, resolvedPath);
            return true;
        }
        else
        {
            spdlog::error(L"Could not find path relative to plugin: {}", resolvedPath.wstring().c_str());
            return false;
        }
    }
}

std::wstring ScriptCompilationSystem::GetCompilationArgs(const FixedWString& aOriginal)
{
    fmt::wmemory_buffer buffer;

    if (m_hasCustomBlob)
    {
        spdlog::info("Using scriptsBlobPath");
        fmt::format_to(std::back_inserter(buffer), LR"(-compile "{}" "{}")", m_paths.GetR6Scripts(), m_customBlobPath);
    }
    else
    {
        fmt::format_to(std::back_inserter(buffer), L"{}", aOriginal.str);
    }

    spdlog::info("Adding paths to redscript compilation:");

    auto pathsFilePath = m_paths.GetRedscriptPathsFile();
    std::wofstream pathsFile(pathsFilePath, std::ios::out);

    for (const auto& [plugin, path] : m_scriptPaths)
    {
        spdlog::info(L"{}: '{}'", plugin->GetName(), path);
        pathsFile << path.wstring() << std::endl;
    }

    spdlog::info(L"Paths written to: '{}'", pathsFilePath);
    fmt::format_to(std::back_inserter(buffer), LR"( -compilePathsFile "{}")", pathsFilePath);

    return {buffer.data(), buffer.size()};
}

const ScriptCompilationSystem::Map_t& ScriptCompilationSystem::GetScriptPaths() const
{
    return m_scriptPaths;
}

SourceRefRepository& ScriptCompilationSystem::GetSourceRefRepository()
{
    return m_sourceRefs;
}
