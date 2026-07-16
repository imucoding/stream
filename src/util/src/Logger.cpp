#include "Logger.h"

boost::log::sources::severity_logger<int> verbose(0); // Dominating output
boost::log::sources::severity_logger<int> debug(1);   // Follow what is happening
boost::log::sources::severity_logger<int> info(2);    // Should be informed about
boost::log::sources::severity_logger<int> warning(3); // Strange events
boost::log::sources::severity_logger<int> error(4);   // Recoverable errors
boost::log::sources::severity_logger<int> fatal(5);   // Unrecoverable errors

BOOST_LOG_ATTRIBUTE_KEYWORD(severity, "Severity", int)
BOOST_LOG_ATTRIBUTE_KEYWORD(thread_id, "ThreadID", boost::log::attributes::current_thread_id::value_type)
