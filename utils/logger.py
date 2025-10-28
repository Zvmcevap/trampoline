import spdlog as spd


console_logger = spd.ConsoleLogger("console", True, True, True)
console_logger.set_level(spd.LogLevel.TRACE)
console_logger.trace('Console logger started')