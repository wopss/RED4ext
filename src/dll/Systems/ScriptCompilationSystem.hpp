#pragma once

#include "Hook.hpp"
#include "ISystem.hpp"
#include "Paths.hpp"
#include "PluginBase.hpp"
#include "SourceRefRepository.hpp"

struct FixedWString
{
    uint32_t length;
    uint32_t maxLength;
    const wchar_t* str;
};

class ScriptCompilationSystem : public ISystem
{
    using Map_t = std::unordered_multimap<std::shared_ptr<PluginBase>, std::filesystem::path>;
    using MapIter_t = Map_t::iterator;

public:
    ScriptCompilationSystem(const Paths& aPaths);

    ESystemType GetType() final;

    void Startup() final;
    void Shutdown() final;

    bool Add(std::shared_ptr<PluginBase> aPlugin, const wchar_t* aPath);

    void SetCustomBlob(const std::filesystem::path& aPath);
    const std::filesystem::path& GetCustomBlob() const;
    bool HasCustomBlob() const;

    std::filesystem::path GetOriginalBlob() const;
    bool IsOriginalBlob(const std::filesystem::path& aPath) const;

    void SetRedscriptBlob(const std::filesystem::path& aPath);
    const std::filesystem::path& GetRedscriptBlob() const;
    bool HasRedscriptBlob() const;
    bool IsRedscriptBlob(const std::filesystem::path& aPath) const;

    void RegisterNeverRefType(std::string aType);
    const std::vector<std::string>& GetNeverRefTypes() const;

    void RegisterMixedRefType(std::string aType);
    const std::vector<std::string>& GetMixedRefTypes() const;

    std::wstring GetCompilationArgs(const FixedWString& aOriginal);
    const Map_t& GetScriptPaths() const;

    SourceRefRepository& GetSourceRefRepository();

private:
    void Add(std::shared_ptr<PluginBase> aPlugin, std::filesystem::path path);

    const Paths& m_paths;

    std::mutex m_mutex;
    Map_t m_scriptPaths;
    bool m_hasCustomBlob;
    std::filesystem::path m_customBlobPath;
    bool m_hasRedscriptBlob;
    std::filesystem::path m_redscriptBlobPath;
    SourceRefRepository m_sourceRefs;
    std::vector<std::string> m_neverRefTypes;
    std::vector<std::string> m_mixedRefTypes;
};
