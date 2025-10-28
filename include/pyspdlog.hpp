#pragma once
#include <pybind11/pybind11.h>
#include <spdlog/spdlog.h>
#include <spdlog/sinks/sink.h>
#include <spdlog/async.h>
#include <spdlog/async_logger.h>

namespace spd = spdlog;
namespace py = pybind11;

namespace logger
{
    class Logger;
    inline bool g_async_mode_on = false;
    inline auto g_async_overflow_policy = spdlog::async_overflow_policy::block;

    inline std::unordered_map<std::string, Logger *> g_loggers;
    inline std::mutex mutex_loggers;

    class Sink
    {
    public:
        Sink() {}
        Sink(const spd::sink_ptr &sink);
        virtual ~Sink() {}
        virtual void log(const spd::details::log_msg &msg);
        bool should_log(int msg_level) const;
        void set_level(int log_level);
        int level() const;

        spd::sink_ptr get_sink() const;

    protected:
        spd::sink_ptr _sink{nullptr};
    };

    class Logger
    {
    public:
        using async_factory_nb = spd::async_factory_impl<spd::async_overflow_policy::overrun_oldest>;

        Logger(const std::string &name, bool async_mode);

        virtual ~Logger() {}
        std::string name() const;
        void log(int level, const std::string &msg) const;
        void trace(const std::string &msg) const;
        void debug(const std::string &msg) const;
        void info(const std::string &msg) const;
        void warn(const std::string &msg) const;
        void error(const std::string &msg) const;
        void critical(const std::string &msg) const;

        bool should_log(int level) const;
        void set_level(int level);
        int level() const;
        void set_pattern(const std::string &pattern, spd::pattern_time_type type = spd::pattern_time_type::local);

        // automatically call flush() if message level >= log_level
        void flush_on(int log_level);

        void flush();
        bool async();
        void close();
        std::vector<Sink> sinks() const;
        void set_error_handler(spd::err_handler handler);
        std::shared_ptr<spdlog::logger> get_underlying_logger();

    protected:
        const std::string _name;
        bool _async;
        std::shared_ptr<spdlog::logger> _logger{nullptr};
    };

    class ConsoleLogger : public Logger
    {
    public:
        ConsoleLogger(const std::string &logger_name, bool multithreaded, bool standard_out, bool colored, bool async_mode = g_async_mode_on);
    };

    class FileLogger : public Logger
    {
    public:
        FileLogger(const std::string &logger_name, const std::string &filename, bool multithreaded, bool truncate = false, bool async_mode = g_async_mode_on);
    };
}