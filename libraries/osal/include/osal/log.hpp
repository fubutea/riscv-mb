#ifndef OSAL_LOG_HPP
#define OSAL_LOG_HPP

#include <cstddef>
#include <nanoprintf.h>

#include "osal/io_operations.hpp"
#include "osal/mutex.hpp"

namespace osal {

/*! \brief  Null device, usable as a data sink.
 *
 */
class dev_null final : public io_operations {
public:
    /*! \brief Writes the data to the null-device.
     *
     *  \param[in]  data    Data to write.
     *  \param[in]  timeout Timeout to use.
     *  \return             Returns the length of the passed in data range.
     *
     *  Writing to this device does nothing.
     */
    auto write(std::span<const std::byte> data,
               osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> osal::io_operations::io_result override;

    /*! \brief Writes the data to the null-device.
     *
     *  \param[in]  buffer  Buffer to write to.
     *  \param[in]  timeout Timeout to use.
     *  \return             Returns the length of the passed in data range.
     *
     *  Reading from this device causes the buffer to be overwritten with all zero.
     */
    auto read(std::span<std::byte> buffer, osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> osal::io_operations::io_result override;
};

/*! brief Logging class to log text via an IO device.
 */
class logger {
public:
    /*! \brief The constructor.
     *
     *  \param[in]  io_device   The device to use for output.
     */
    logger(io_operations& io_device);

    /*\brief Logs the provided arguments in a formatted matter.
     * \tparam  Args
     * \param[in]   fmt     The format string to use.
     * \param[in]   args    The args to insert in the format string.
     */
    template<class... Args>
    auto log(const char* fmt, Args... args) -> void;

    /*! \brief Updates the device to use for the logging output.
     *
     *  \param[in]  io_device   The device to use for output.
     *
     *  The default device is the null-device.
     */
    auto set_io_device(io_operations& io_device) -> void;
private:
    /*! \brief Callback function for nanoprintf to output characters.
     */
    static auto putc(int c, void* ctx) -> void;

    io_operations* io_device_;    //!< Handle to the IO device to use.
    osal::mutex mutex_ {};        //!< Mutex to serialize access to the logger.
};

//! Standard system logger instance. Logs to dev-null per default.
extern logger sysout;

template<class... Args>
auto logger::log(const char* fmt, Args... args) -> void {
    osal::lock_guard guard {mutex_};
    npf_pprintf(&osal::logger::putc, this, fmt, args...);
}

}    // namespace osal
#endif
