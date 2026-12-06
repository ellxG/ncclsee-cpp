#pragma once
#define NCCLSEE_LOG_LEVEL_TRACE    0
#define NCCLSEE_LOG_LEVEL_DEBUG    1
#define NCCLSEE_LOG_LEVEL_INFO     2
#define NCCLSEE_LOG_LEVEL_WARN     3
#define NCCLSEE_LOG_LEVEL_ERROR    4
#define NCCLSEE_LOG_LEVEL_CRITICAL 5
#define NCCLSEE_LOG_LEVEL_OFF      6

#ifndef NCCLSEE_ACTIVE_LOG_LEVEL
  #define NCCLSEE_ACTIVE_LOG_LEVEL NCCLSEE_LOG_LEVEL_ERROR
#endif

#if NCCLSEE_ACTIVE_LOG_LEVEL < NCCLSEE_LOG_LEVEL_OFF
  #include <spdlog/spdlog.h>
#endif

#if NCCLSEE_ACTIVE_LOG_LEVEL <= NCCLSEE_LOG_LEVEL_TRACE
  #define NCCLSEE_LOG_TRACE(...) spdlog::trace(__VA_ARGS__)
#else
  #define NCCLSEE_LOG_TRACE(...) ((void)0)
#endif

#if NCCLSEE_ACTIVE_LOG_LEVEL <= NCCLSEE_LOG_LEVEL_DEBUG
  #define NCCLSEE_LOG_DEBUG(...) spdlog::debug(__VA_ARGS__)
#else
  #define NCCLSEE_LOG_DEBUG(...) ((void)0)
#endif

#if NCCLSEE_ACTIVE_LOG_LEVEL <= NCCLSEE_LOG_LEVEL_INFO
  #define NCCLSEE_LOG_INFO(...) spdlog::info(__VA_ARGS__)
#else
  #define NCCLSEE_LOG_INFO(...) ((void)0)
#endif

#if NCCLSEE_ACTIVE_LOG_LEVEL <= NCCLSEE_LOG_LEVEL_WARN
  #define NCCLSEE_LOG_WARN(...) spdlog::warn(__VA_ARGS__)
#else
  #define NCCLSEE_LOG_WARN(...) ((void)0)
#endif

#if NCCLSEE_ACTIVE_LOG_LEVEL <= NCCLSEE_LOG_LEVEL_ERROR
  #define NCCLSEE_LOG_ERROR(...) spdlog::error(__VA_ARGS__)
#else
  #define NCCLSEE_LOG_ERROR(...) ((void)0)
#endif

#if NCCLSEE_ACTIVE_LOG_LEVEL <= NCCLSEE_LOG_LEVEL_CRITICAL
  #define NCCLSEE_LOG_CRITICAL(...) spdlog::critical(__VA_ARGS__)
#else
  #define NCCLSEE_LOG_CRITICAL(...) ((void)0)
#endif

// Macro based logging for better runtime performance - compile time removal of logs
// spdlog also has macro-based logging built in
// using custom macros allows avoiding importing spdlog.h at all

// TODO
//spdlog::shutdown(); //https://github.com/gabime/spdlog/wiki/FAQ – Memory Leak
