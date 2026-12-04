#pragma once

#include <cstddef>
#include <functional>
#include <string>
#include <vector>

namespace medicat {

constexpr unsigned kMedicatPresenceProceedThresholdPercent = 25;

struct VerifyProgress {
    size_t current = 0;
    size_t total = 0;
    std::wstring file;
};

struct VerifyFileLogEntry {
    size_t current = 0;
    size_t total = 0;
    std::wstring line;
};

struct VerifyResult {
    bool success = false;
    size_t totalFiles = 0;
    size_t skippedFiles = 0;
    size_t verifiedFiles = 0;
    size_t failedFiles = 0;
    size_t missingFiles = 0;
    size_t hashMismatchFiles = 0;
    std::vector<std::wstring> failures;
    std::wstring error;
    std::wstring failedListPath;
    std::wstring checkLogPath;
};

struct VerifyOptions {
    std::wstring driveRoot;
    std::wstring installerRoot;
    std::wstring tempDir;
    std::wstring manifestPath;
    std::wstring failedListPath;
    std::wstring checkLogPath;
    std::function<void(const VerifyProgress&)> onProgress;
    std::function<void(const VerifyFileLogEntry&)> onFileLog;
    std::function<void(const std::wstring&)> onLog;
    size_t threadCount = 0;
};

struct MedicatPresenceMarker {
    const wchar_t* relativePath = nullptr;
    bool isDirectory = false;
    unsigned weight = 0;
};

struct MedicatPresenceResult {
    unsigned scorePercent = 0;
    unsigned markersFound = 0;
    unsigned markersTotal = 0;
    unsigned weightFound = 0;
    unsigned weightTotal = 0;
    bool likelyInstalled = false;
    std::vector<std::wstring> foundMarkers;
    std::vector<std::wstring> missingMarkers;
};

bool EnsureMedicatMd5Manifest(const std::wstring& installerRoot, const std::wstring& tempDir,
                              std::wstring& manifestPath, std::wstring& error);
MedicatPresenceResult CheckMedicatPresenceOnDrive(const std::wstring& driveRoot);
VerifyResult VerifyMedicatFiles(const VerifyOptions& options);
using FileHashProgressFn = std::function<void(uint64_t bytesRead, uint64_t totalBytes)>;
bool ComputeFileMd5(const std::wstring& path, std::string& outHex, std::wstring& error, uint64_t* outBytesRead = nullptr,
                    const FileHashProgressFn& onProgress = {});

// Merge base MedicatFiles.md5 with an update-pack manifest: drop remove paths, pack entries win.
bool WriteMergedMd5Manifest(const std::wstring& baseManifestPath, const std::wstring& packManifestPath,
                            const std::vector<std::wstring>& removePaths, const std::wstring& outPath,
                            std::wstring& error);

// failed_files.txt lines look like "relative\\path (hash mismatch)". Returns path before " (".
std::wstring RelativePathFromFailureDetail(const std::wstring& detail);
// Load UTF-8 (optional BOM) failed_files.txt into detail lines. Returns false if the file cannot be read.
bool ReadFailedFilesList(const std::wstring& path, std::vector<std::wstring>& outFailureDetails);

}  // namespace medicat
