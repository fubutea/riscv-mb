#ifndef OSAL_IO_OPERATIONS_HPP
#define OSAL_IO_OPERATIONS_HPP

#include <cstddef>
#include <span>

#include "osal/chrono.hpp"
#include "osal/error.hpp"

namespace osal {

/*! \brief An interface class for IO devices.
 */
class io_operations {
public:
    /*! \brief Result structure for IO operations.
     */
    struct io_result {
        osal::error_code status;     //!< The status of the operation.
        size_t bytes_transferred;    //!< The number of bytes transferred.
    };

    virtual ~io_operations() = default;

    /*! \brief Interface for writing data to IO devices.
     *
     *  \param[in]  data    The data to write.
     *  \param[in]  timeout The timeout to apply to write operations.
     *
     *  Passing osal::nanoseconds::zero(), the default, is for non-blocking operations.
     *  Using max() for permanently blocking and everything in between is for timed
     *  blocking operations.
     */
    virtual auto write(std::span<const std::byte> data,
                       osal::nanoseconds timeout = osal::nanoseconds::zero()) -> io_result = 0;

    /*! \brief Interface for reading data from IO devices.
     *
     *  \param[in]  buffer  The buffer to write data to.
     *  \param[in]  timeout The timeout to apply to read operations.
     *
     *  Passing osal::nanoseconds::zero(), the default, is for non-blocking operations.
     *  Using max() for permanently blocking and everything in between is for timed
     *  blocking operations.
     */
    virtual auto read(std::span<std::byte> buffer,
                      osal::nanoseconds timeout = osal::nanoseconds::zero()) -> io_result = 0;
};
}    // namespace osal

#endif
