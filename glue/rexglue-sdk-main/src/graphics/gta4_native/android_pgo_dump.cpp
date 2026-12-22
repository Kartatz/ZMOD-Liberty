// Profile-guided optimization for the gta4-native renderer, recording build only.
// Android never runs atexit for an app process, so the counters are written
// from a background thread on a fixed interval; each write replaces the file
// with the cumulative counters of this process. The .gcda (GCC) or .profraw
// (Clang) files land in Download/ZMOD-PGO (or Android/data/com.libertyrecomp/
// files/pgo); see os/android/pgo/README.md.
#if defined(LIBERTY_PGO_GENERATE)

#include <android/log.h>
#include <sys/stat.h>
#include <unistd.h>

#include <chrono>
#include <cstdlib>
#include <string>
#include <thread>

#if defined(__GNUC__) && !defined(__clang__)
#define LIBERTY_PGO_GCOV 1
#else
#define LIBERTY_PGO_GCOV 0
#endif

#ifndef LIBERTY_PGO_GCOV_DIR
#define LIBERTY_PGO_GCOV_DIR "/storage/emulated/0/Download/ZMOD-PGO"
#endif

#if LIBERTY_PGO_GCOV
extern "C" void __gcov_dump(void);
extern "C" void __gcov_reset(void);
#else
extern "C" int __llvm_profile_write_file(void);
extern "C" void __llvm_profile_set_filename(const char*);
#endif

namespace {

constexpr std::chrono::seconds kPgoDumpInterval{LIBERTY_PGO_GCOV ? 600 : 60};

struct PgoDumper {
  PgoDumper() {
    std::thread([] {
      // ZMOD Liberty: write where a player can pick the files up with any file
      // manager: Download/ZMOD-PGO when the app has "All files access" (it asks
      // for it to install the game), else Android/data/com.libertyrecomp/
      // files/pgo (HOME, set by LibertyActivity before the first write), else
      // the private files folder.
      std::this_thread::sleep_for(kPgoDumpInterval);
      std::string directory = LIBERTY_PGO_GCOV_DIR;
      mkdir(directory.c_str(), 0775);
      if (access(directory.c_str(), W_OK) != 0) {
        const char* home = std::getenv("HOME");
        directory = home && *home ? std::string(home) + "/pgo"
                                  : std::string("/data/data/com.libertyrecomp/files/pgo");
        mkdir(directory.c_str(), 0700);
      }
#if LIBERTY_PGO_GCOV
      int strip = 0;
      for (const char* c = LIBERTY_PGO_GCOV_DIR; *c; ++c) {
        if (*c == '/') ++strip;
      }
      setenv("GCOV_PREFIX", directory.c_str(), 1);
      const std::string strip_text = std::to_string(strip);
      setenv("GCOV_PREFIX_STRIP", strip_text.c_str(), 1);
      __android_log_print(ANDROID_LOG_WARN, "LibertyRecomp", "pgo: writing gcda to %s", directory.c_str());
      for (bool first = true;; first = false) {
        if (!first) std::this_thread::sleep_for(kPgoDumpInterval);
        __gcov_dump();
        __gcov_reset();
        __android_log_print(ANDROID_LOG_WARN, "LibertyRecomp", "pgo: profile written");
      }
#else
      static std::string pattern = directory + "/rexgpu-%p.profraw";
      __llvm_profile_set_filename(pattern.c_str());
      __android_log_print(ANDROID_LOG_WARN, "LibertyRecomp", "pgo: writing %s", pattern.c_str());
      for (bool first = true;; first = false) {
        if (!first) std::this_thread::sleep_for(kPgoDumpInterval);
        const int result = __llvm_profile_write_file();
        __android_log_print(ANDROID_LOG_WARN, "LibertyRecomp", "pgo: profile written (%d)", result);
      }
#endif
    }).detach();
  }
};

PgoDumper pgo_dumper;

}  // namespace

#endif
