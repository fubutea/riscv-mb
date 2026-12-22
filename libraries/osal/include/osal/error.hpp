#ifndef OSAL_ERROR_HPP
#define OSAL_ERROR_HPP

namespace osal {
enum class error_code {
    ok             = 0,      //!< No errors
    no_ent         = 2,      //!< No such file or directory
    intr           = 4,      //!< Interrupted system call
    io             = 5,      //!< I/O error
    nxio           = 6,      //!< No such device or address
    badf           = 9,      //!< Bad file number
    again          = 11,     //!< No more processes
    would_block    = 11,     //!< Operation would block
    no_mem         = 12,     //!< Not enough memory
    acces          = 13,     //!< Permission denied
    fault          = 14,     //!< Bad address
    busy           = 16,     //!< Mount device busy
    exist          = 17,     //!< File exists
    xdev           = 18,     //!< Cross-device link
    no_dev         = 19,     //!< No such device
    not_dir        = 20,     //!< Not a directory
    is_dir         = 21,     //!< Is a directory
    inval          = 22,     //!< Invalid argument
    no_spc         = 28,     //!< No space left on device
    spipe          = 29,     //!< Illegal seek
    rofs           = 30,     //!< Read only file system
    unatch         = 42,     //!< Protocol driver not attached
    bade           = 50,     //!< Invalid exchange
    ftype          = 79,     //!< Inappropriate file type or format
    nm_file        = 89,     //!< No more files
    not_empty      = 90,     //!< Directory not empty
    name_too_long  = 91,     //!< File or path name too long
    op_not_supp    = 95,     //!< Operation not supported on transport endpoint
    af_no_support  = 97,     //!< Address family not supported by protocol
    no_bufs        = 105,    //!< No buffer space available
    no_proto_opt   = 109,    //!< Protocol not available
    addr_in_use    = 112,    //!< Address already in use
    timed_out      = 116,    //!< Connection timed out
    in_progress    = 119,    //!< Connection already in progress
    already        = 120,    //!< Socket already connected
    addr_not_avail = 125,    //!< Address not available
    is_conn        = 127,    //!< Socket is already connected
    not_conn       = 128,    //!< Socket is not connected
    no_medium      = 135,    //!< No medium inserted
    ilseq          = 138,    //!< An invalid UTF-16 sequence was encountered.
    canceled       = 140,    //!< Operation canceled.
};
}

#endif
