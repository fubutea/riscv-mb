#ifndef DRIVERS_CADENCE_GEM_HPP
#define DRIVERS_CADENCE_GEM_HPP

#include <cstdint>

#include <core/io_operations.hpp>
#include <core/mac.hpp>
#include <core/register.hpp>

namespace drivers {

/* Consult UG585 v1.14 p. 1324 */

class cadence_gem : public core::io_operations {
public:
#pragma pack(push, 1)

    /*! \brief Network control register.
     */
    struct NWCTRL {
        uint32_t reserved                : 1;
        uint32_t local_loopback          : 1;
        uint32_t rx_enable               : 1;
        uint32_t tx_enable               : 1;
        uint32_t management_port_enable  : 1;
        uint32_t statistics_clear        : 1;
        uint32_t statistics_increment    : 1;
        uint32_t statistics_write_enable : 1;
        uint32_t back_pressure           : 1;
        uint32_t transmit_start          : 1;
        uint32_t transmit_halt           : 1;
        uint32_t transmit_pause          : 1;
        uint32_t transmit_zero_pause     : 1;
        uint32_t reserved_1              : 3;
        uint32_t en_pfc_pri_pause        : 1;
        uint32_t tx_pfc_pri_pri_pause    : 1;
        uint32_t flush_next_rx_dpram     : 1;
        uint32_t reserved_2              : 13;
    };

    static_assert(sizeof(NWCTRL) == sizeof(uint32_t));

    /*! \brief Network configuration register.
     */
    struct NWCFG {
        uint32_t speed                 : 1;
        uint32_t full_duplex_enable    : 1;
        uint32_t nvlan_discard_mask    : 1;
        uint32_t reserved              : 1;
        uint32_t copy_all_enable       : 1;
        uint32_t bcast_disable         : 1;
        uint32_t mcast_hash_enable     : 1;
        uint32_t ucast_hash_enable     : 1;
        uint32_t enable_rx_1536        : 1;
        uint32_t ext_addr_match_enable : 1;
        uint32_t gigabit_mode_enable   : 1;
        uint32_t pcs_select            : 1;
        uint32_t retry_test_enable     : 1;
        uint32_t pause_en              : 1;
        uint32_t recv_buf_offset       : 2;
        uint32_t length_err_discard    : 1;
        uint32_t fcs_remove            : 1;
        uint32_t mdc_clock_div         : 3;
        uint32_t dbus_width            : 2;
        uint32_t pause_copy_disable    : 1;
        uint32_t rx_csum_enable        : 1;
        uint32_t hdrx_en               : 1;
        uint32_t fcs_ignore            : 1;
        uint32_t sgmii_enable          : 1;
        uint32_t ipg_stretch_enable    : 1;
        uint32_t bad_preamble_enable   : 1;
        uint32_t ignore_ipg_rx_err     : 1;
        uint32_t unidir_en             : 1;
    };

    static_assert(sizeof(NWCFG) == sizeof(uint32_t));

    /*! \brief Network status register.
     */
    struct NWSR {
        uint32_t pcs_link_state      : 1;
        uint32_t status_mdio_in      : 1;
        uint32_t phy_mgmt_idle       : 1;
        uint32_t pcs_autoneg_dup_res : 1;
        uint32_t autoneg_paus_rx_res : 1;
        uint32_t autoneg_paus_tx_res : 1;
        uint32_t pfc_pri_pause_neg   : 1;
        uint32_t reserved            : 25;
    };

    static_assert(sizeof(NWSR) == sizeof(uint32_t));

    /*! \brief DMA configuration register.
     */
    struct DMACR {
        uint32_t burst_length              : 5;
        uint32_t reserved                  : 1;
        uint32_t endian_swap_mgmt_enable   : 1;
        uint32_t endian_swap_packet_enable : 1;
        uint32_t rx_size                   : 2;
        uint32_t tx_size                   : 1;
        uint32_t checksum_offloading       : 1;
        uint32_t reserved_1                : 4;
        uint32_t dma_rx_buf_size           : 8;
        uint32_t disc_when_no_ahb          : 1;
        uint32_t reserved_2                : 7;
    };

    static_assert(sizeof(DMACR) == sizeof(uint32_t));

    /*! \brief Transmit status.
     */
    struct TXSR {
        uint32_t used_bit_read        : 1;
        uint32_t frame_rx             : 1;
        uint32_t retry_limit_exceeded : 1;
        uint32_t tx_go                : 1;
        uint32_t tx_frame_corruption  : 1;
        uint32_t tx_complete          : 1;
        uint32_t tx_underrun          : 1;
        uint32_t late_collision       : 1;
        uint32_t hresp_no_ok          : 1;
        uint32_t reserved             : 23;
    };

    static_assert(sizeof(TXSR) == sizeof(uint32_t));

    /*! \brief Receive buffer queue base address.
     */
    struct RXQBASE {
        uint32_t reserved : 2;
        uint32_t address  : 30;
    };

    static_assert(sizeof(RXQBASE) == sizeof(uint32_t));

    /*! \brief Transmit buffer queue base address.
     */
    struct TXQBASE {
        uint32_t reserved : 2;
        uint32_t address  : 30;
    };

    static_assert(sizeof(TXQBASE) == sizeof(uint32_t));

    struct RXSR {
        uint32_t buffer_not_available : 1;
        uint32_t frame_received       : 1;
        uint32_t receive_overrun      : 1;
        uint32_t hresp_not_ok         : 1;
        uint32_t reserved             : 28;
    };

    static_assert(sizeof(RXSR) == sizeof(uint32_t));

    /*! \brief Interrupt status.
     */
    struct ISR {
        uint32_t mgmt_frame_sent         : 1;
        uint32_t receive_complete        : 1;
        uint32_t rx_used_bit_read        : 1;
        uint32_t tx_used_bit_read        : 1;
        uint32_t reserved                : 1;
        uint32_t retry_limit_exceeded    : 1;
        uint32_t tx_frame_corruption     : 1;
        uint32_t tx_complete             : 1;
        uint32_t reserved_1              : 1;
        uint32_t link_change             : 1;
        uint32_t rx_overrun              : 1;
        uint32_t hresp_not_ok            : 1;
        uint32_t pause_frame_nonzero     : 1;
        uint32_t pause_time_zero         : 1;
        uint32_t pause_frame_transmitted : 1;
        uint32_t external_interrupt      : 1;
        uint32_t auto_neg_complete       : 1;
        uint32_t partner_pg_rx           : 1;
        uint32_t reserved_2              : 8;
        uint32_t tsu_sec_increment       : 1;
        uint32_t reserved_3              : 5;
    };

    static_assert(sizeof(ISR) == sizeof(uint32_t));

    /*! \brief Interrupt enable.
     */
    struct IER {
        uint32_t mgmt_frame_sent         : 1;
        uint32_t receive_complete        : 1;
        uint32_t rx_used_bit_read        : 1;
        uint32_t tx_used_bit_read        : 1;
        uint32_t tx_buffer_underrun      : 1;
        uint32_t retry_limit_exceeded    : 1;
        uint32_t tx_frame_corruption     : 1;
        uint32_t tx_complete             : 1;
        uint32_t reserved_1              : 1;
        uint32_t link_change             : 1;
        uint32_t rx_overrun              : 1;
        uint32_t hresp_not_ok            : 1;
        uint32_t pause_frame_nonzero     : 1;
        uint32_t pause_time_zero         : 1;
        uint32_t pause_frame_transmitted : 1;
        uint32_t external_interrupt      : 1;
        uint32_t auto_neg_complete       : 1;
        uint32_t partner_pg_rx           : 1;
        uint32_t reserved_2              : 8;
        uint32_t tsu_sec_increment       : 1;
        uint32_t reserved_3              : 5;
    };

    static_assert(sizeof(IER) == sizeof(uint32_t));

    /*! \brief Interrupt disable.
     */
    struct IDR {
        uint32_t mgmt_frame_sent         : 1;
        uint32_t receive_complete        : 1;
        uint32_t rx_used_bit_read        : 1;
        uint32_t tx_used_bit_read        : 1;
        uint32_t tx_buffer_underrun      : 1;
        uint32_t retry_limit_exceeded    : 1;
        uint32_t tx_frame_corruption     : 1;
        uint32_t tx_complete             : 1;
        uint32_t reserved_1              : 1;
        uint32_t link_change             : 1;
        uint32_t rx_overrun              : 1;
        uint32_t hresp_not_ok            : 1;
        uint32_t pause_frame_nonzero     : 1;
        uint32_t pause_time_zero         : 1;
        uint32_t pause_frame_transmitted : 1;
        uint32_t external_interrupt      : 1;
        uint32_t auto_neg_complete       : 1;
        uint32_t partner_pg_rx           : 1;
        uint32_t reserved_2              : 8;
        uint32_t tsu_sec_increment       : 1;
        uint32_t reserved_3              : 5;
    };

    static_assert(sizeof(IDR) == sizeof(uint32_t));

    /*! \brief Interrupt mask status.
     */
    struct IMR {
        uint32_t mgmt_frame_sent         : 1;
        uint32_t receive_complete        : 1;
        uint32_t rx_used_bit_read        : 1;
        uint32_t tx_used_bit_read        : 1;
        uint32_t tx_buffer_underrun      : 1;
        uint32_t retry_limit_exceeded    : 1;
        uint32_t tx_frame_corruption     : 1;
        uint32_t tx_complete             : 1;
        uint32_t reserved_1              : 1;
        uint32_t link_change             : 1;
        uint32_t rx_overrun              : 1;
        uint32_t hresp_not_ok            : 1;
        uint32_t pause_frame_nonzero     : 1;
        uint32_t pause_time_zero         : 1;
        uint32_t pause_frame_transmitted : 1;
        uint32_t external_interrupt      : 1;
        uint32_t auto_neg_complete       : 1;
        uint32_t partner_pg_rx           : 1;
        uint32_t reserved_2              : 8;
        uint32_t tsu_sec_increment       : 1;
        uint32_t reserved_3              : 5;
    };

    static_assert(sizeof(IMR) == sizeof(uint32_t));

    /*! \brief PHY maintenance register.
     */
    struct PHYMNTNC {
        uint32_t data             : 16;
        uint32_t must_10          : 2;
        uint32_t register_address : 5;
        uint32_t phy_address      : 5;
        uint32_t operation        : 2;    // 0b10 is read, 0b01 is write.
        uint32_t clause_22        : 1;
    };

    static_assert(sizeof(PHYMNTNC) == sizeof(uint32_t));

    /*! \brief Received pause quantum.
     */
    struct RXPAUSE {
        uint32_t rx_pauseq : 16;
        uint32_t reserved  : 16;
    };

    static_assert(sizeof(RXPAUSE) == sizeof(uint32_t));

    /*! \brief Received pause quantum.
     */
    struct TXPAUSE {
        uint32_t rx_pauseq : 16;
        uint32_t reserved  : 16;
    };

    static_assert(sizeof(TXPAUSE) == sizeof(uint32_t));

    /*! \brief Hash register bottom [31:0].
     */
    struct HASHL {
        uint32_t address : 32;
    };

    static_assert(sizeof(HASHL) == sizeof(uint32_t));

    /*! \brief Hash register top [63:32].
     */
    struct HASHH {
        uint32_t address : 32;
    };

    static_assert(sizeof(HASHH) == sizeof(uint32_t));

    /*! \brief Specific address bottom [31:0]
     */
    struct LADDRL {
        uint32_t address : 32;
    };

    static_assert(sizeof(LADDRL) == sizeof(uint32_t));

    /*! \brief Specific address top [63:32]
     */
    struct LADDRH {
        uint32_t address : 32;
    };

    static_assert(sizeof(LADDRH) == sizeof(uint32_t));

    /*! \brief Type ID match.
     */
    struct MATCH {
        uint32_t type_id_match : 16;
        uint32_t reserved      : 15;
        uint32_t copy_en       : 1;
    };

    static_assert(sizeof(MATCH) == sizeof(uint32_t));

    /*! \brief Wake on LAN.
     */
    struct WAKE_ON_LAN {
        uint32_t arp_req_ip_addr   : 16;
        uint32_t magic_pkt_en      : 1;
        uint32_t arp_req_en        : 1;
        uint32_t spec_addr_reg1_en : 1;
        uint32_t multi_hash_en     : 1;
        uint32_t reserved          : 12;
    };

    static_assert(sizeof(WAKE_ON_LAN) == sizeof(uint32_t));

    /*! \brief IPG stretch register.
     */
    struct STRETCH {
        uint32_t ipg_stretch : 16;
        uint32_t reserved    : 16;
    };

    static_assert(sizeof(STRETCH) == sizeof(uint32_t));

    /*! \brief Stacked VLAN register.
     */
    struct STACKED_VLAN {
        uint32_t user_def_vlan_type : 16;
        uint32_t reserved           : 15;
        uint32_t stacked_vlan_en    : 1;
    };

    static_assert(sizeof(STACKED_VLAN) == sizeof(uint32_t));

    /*! \brief Transmit PFC pause register.
     */
    struct TX_PFC_PAUSE {
        uint32_t pri_en_vec_val : 8;
        uint32_t pauseq_sel     : 8;
        uint32_t reserved       : 16;
    };

    static_assert(sizeof(TX_PFC_PAUSE) == sizeof(uint32_t));

    /*! \brief Specific address mask 1 bottom.
     */
    struct SPEC_ADDR1_MASK_BOT {
        uint32_t mask_bits;
    };

    static_assert(sizeof(SPEC_ADDR1_MASK_BOT) == sizeof(uint32_t));

    /*! \brief Specific address mask 1 top.
     */
    struct SPEC_ADDR1_MASK_TOP {
        uint32_t mask_bits;
    };

    static_assert(sizeof(SPEC_ADDR1_MASK_TOP) == sizeof(uint32_t));

    /*! \brief Module ID.
     */
    struct MODULE_ID {
        uint32_t module_revision : 16;
        uint32_t module_id       : 16;
    };

    static_assert(sizeof(MODULE_ID) == sizeof(uint32_t));

    /*! \brief Octets transmitted [31:0] in frame without error.
     */
    struct OCTTXL {
        uint32_t transmitted_octets;
    };

    static_assert(sizeof(OCTTXL) == sizeof(uint32_t));

    /*! \brief Octets transmitted [47:32] in frame without error.
     */
    struct OCTTXH {
        uint32_t transmitted_octets : 16;
        uint32_t reserved           : 16;
    };

    static_assert(sizeof(OCTTXH) == sizeof(uint32_t));

    /*! \brief Frames transmitted.
     */
    struct TXCNT {
        uint32_t count;
    };

    static_assert(sizeof(TXCNT) == sizeof(uint32_t));

    /*! \brief Broadcast frames transmitted.
     */
    struct TXBCCNT {
        uint32_t count;
    };

    static_assert(sizeof(TXBCCNT) == sizeof(uint32_t));

    /*! \brief Multicast frames transmitted.
     */
    struct TXMCCNT {
        uint32_t count;
    };

    static_assert(sizeof(TXMCCNT) == sizeof(uint32_t));

    /*! \brief Pause frames transmitted.
     */
    struct TXPAUSECNT {
        uint32_t count    : 16;
        uint32_t reserved : 16;
    };

    static_assert(sizeof(TXPAUSECNT) == sizeof(uint32_t));

    /*! \brief Frames with 64-byte length transmitted.
     */
    struct TX64CNT {
        uint32_t count;
    };

    static_assert(sizeof(TX64CNT) == sizeof(uint32_t));

    /*! \brief Frames with 65 to 127 byte length transmitted.
     */
    struct TX65CNT {
        uint32_t count;
    };

    static_assert(sizeof(TX65CNT) == sizeof(uint32_t));

    /*! \brief Frames with 128 to 255 byte length transmitted.
     */
    struct TX128CNT {
        uint32_t count;
    };

    static_assert(sizeof(TX128CNT) == sizeof(uint32_t));

    /*! \brief Frames with 256 to 511 byte length transmitted.
     */
    struct TX256CNT {
        uint32_t count;
    };

    static_assert(sizeof(TX256CNT) == sizeof(uint32_t));

    /*! \brief Frames with 512 to 1023 byte length transmitted.
     */
    struct TX512CNT {
        uint32_t count;
    };

    static_assert(sizeof(TX512CNT) == sizeof(uint32_t));

    /*! \brief Frames with 1024 to 1518 byte length transmitted.
     */
    struct TX1024CNT {
        uint32_t count;
    };

    static_assert(sizeof(TX1024CNT) == sizeof(uint32_t));

    /*! \brief Transmit underruns.
     */
    struct TXURUNCNT {
        uint32_t count;
    };

    static_assert(sizeof(TXURUNCNT) == sizeof(uint32_t));

    /*! \brief Single collision frames.
     */
    struct SNGLCOLL {
        uint32_t count    : 18;
        uint32_t reserved : 14;
    };

    static_assert(sizeof(SNGLCOLL) == sizeof(uint32_t));

    /*! \brief Multiple collision frames.
     */
    struct MULTICOLL {
        uint32_t count    : 18;
        uint32_t reserved : 14;
    };

    static_assert(sizeof(MULTICOLL) == sizeof(uint32_t));

    /*! \brief Excessive collision frames.
     */
    struct EXCESSCOLLCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(EXCESSCOLLCNT) == sizeof(uint32_t));

    /*! \brief Late collisions.
     */
    struct LATECOLLCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(LATECOLLCNT) == sizeof(uint32_t));

    /*! \brief Deferred Transmission Frames.
     */
    struct TXDEFERCNT {
        uint32_t count    : 18;
        uint32_t reserved : 14;
    };

    static_assert(sizeof(TXDEFERCNT) == sizeof(uint32_t));

    /*! \brief Carrier sense errors.
     */
    struct TXCSENSECNT {

        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(TXCSENSECNT) == sizeof(uint32_t));

    /*! \brief Octests received [31:0].
     */
    struct OCTRXL {
        uint32_t count;
    };

    static_assert(sizeof(OCTRXL) == sizeof(uint32_t));

    /*! \brief Octests received [47:32].
     */
    struct OCTRXH {
        uint32_t count;
    };

    static_assert(sizeof(OCTRXH) == sizeof(uint32_t));

    /*! \brief Frames received.
     */
    struct RXCNT {
        uint32_t count;
    };

    static_assert(sizeof(RXCNT) == sizeof(uint32_t));

    /*! \brief Broadcast frames received.
     */
    struct RXBROADCNT {
        uint32_t count;
    };

    static_assert(sizeof(RXBROADCNT) == sizeof(uint32_t));

    /*! \brief Multicast frames received.
     */
    struct RXMULTICNT {
        uint32_t count;
    };

    static_assert(sizeof(RXMULTICNT) == sizeof(uint32_t));

    /*! \brief Pause frames received.
     */
    struct RXPAUSECNT {
        uint32_t count    : 16;
        uint32_t reserved : 16;
    };

    static_assert(sizeof(RXPAUSECNT) == sizeof(uint32_t));

    /*! \brief Received frames, 64-byte length.
     */
    struct RX64CNT {
        uint32_t count;
    };

    static_assert(sizeof(RX64CNT) == sizeof(uint32_t));

    /*! \brief Received frames, 65 to 127 bytes.
     */
    struct RX65CNT {
        uint32_t count;
    };

    static_assert(sizeof(RX65CNT) == sizeof(uint32_t));

    /*! \brief Received frames, 128 to 255 bytes.
     */
    struct RX128CNT {
        uint32_t count;
    };

    static_assert(sizeof(RX128CNT) == sizeof(uint32_t));

    /*! \brief Received frames, 256 to 511 bytes.
     */
    struct RX256CNT {
        uint32_t count;
    };

    static_assert(sizeof(RX256CNT) == sizeof(uint32_t));

    /*! \brief Received frames, 512 to 1023 bytes.
     */
    struct RX512CNT {
        uint32_t count;
    };

    static_assert(sizeof(RX512CNT) == sizeof(uint32_t));

    /*! \brief Received frames, 1024 to 1518 bytes.
     */
    struct RX1024CNT {
        uint32_t count;
    };

    static_assert(sizeof(RX1024CNT) == sizeof(uint32_t));

    /*! \brief Undersize frames received.
     */
    struct RXUNDRCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(RXUNDRCNT) == sizeof(uint32_t));

    /*! \brief Oversize frames received.
     */
    struct RXOVRCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(RXOVRCNT) == sizeof(uint32_t));

    /*! \brief Jabbers received.
     */
    struct RXJABCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(RXJABCNT) == sizeof(uint32_t));

    /*! \brief Frame check sequence errors.
     */
    struct RXFCSCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(RXFCSCNT) == sizeof(uint32_t));

    /*! \brief Length field frame errors.
     */
    struct RXLENGTHCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(RXLENGTHCNT) == sizeof(uint32_t));

    /*! \brief Receive symbol errors.
     */
    struct RXSYMBCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(RXSYMBCNT) == sizeof(uint32_t));

    /*! \brief Alignment errors.
     */
    struct RXALIGNCNT {
        uint32_t count    : 10;
        uint32_t reserved : 22;
    };

    static_assert(sizeof(RXALIGNCNT) == sizeof(uint32_t));

    /*! \brief Receive resource errors.
     */
    struct RXRESERRCNT {
        uint32_t count    : 18;
        uint32_t reserved : 14;
    };

    static_assert(sizeof(RXRESERRCNT) == sizeof(uint32_t));

    /*! \brief Receive overrun errors.
     */
    struct RXORCNT {
        uint32_t count    : 18;
        uint32_t reserved : 14;
    };

    static_assert(sizeof(RXORCNT) == sizeof(uint32_t));

    /*! \brief IP header checksum errors.
     */
    struct RXIPCCNT {
        uint32_t count    : 8;
        uint32_t reserved : 24;
    };

    static_assert(sizeof(RXIPCCNT) == sizeof(uint32_t));

    /*! \brief TCP checksum errors.
     */
    struct RXTCPCCNT {
        uint32_t count    : 8;
        uint32_t reserved : 24;
    };

    static_assert(sizeof(RXTCPCCNT) == sizeof(uint32_t));

    /*! \brief UDP checksum error.
     */
    struct RXUDPCCNT {
        uint32_t count    : 8;
        uint32_t reserved : 24;
    };

    static_assert(sizeof(RXUDPCCNT) == sizeof(uint32_t));

    struct DESIGN_CFG2 {
        uint32_t gem_jumbo_max_length : 16;
        uint32_t gem_hprot_value      : 4;
        uint32_t gem_rx_pkt_buffer    : 1;
        uint32_t gem_tx_pkt_buffer    : 1;
        uint32_t gem_rx_pbuf_addr     : 4;
        uint32_t gem_tx_pbuf_addr     : 4;
        uint32_t reserved             : 2;
    };

    static_assert(sizeof(DESIGN_CFG2) == sizeof(uint32_t));

    /*! \brief Design Configuration 3
     */
    struct DESIGN_CFG3 {
        uint32_t gem_rx_fifo_size       : 16;
        uint32_t gem_rx_base2_fifo_size : 16;
    };

    static_assert(sizeof(DESIGN_CFG3) == sizeof(uint32_t));

    /*! \brief Design Configuration 4
     */
    struct DESIGN_CFG4 {
        uint32_t gem_tx_fifo_size       : 16;
        uint32_t gem_tx_base2_fifo_size : 16;
    };

    static_assert(sizeof(DESIGN_CFG4) == sizeof(uint32_t));

    /*! \brief Design Configuration 5
     */
    struct DESIGN_CFG5 {
        uint32_t gem_rx_fifo_cnt_width    : 4;
        uint32_t gem_tx_fifo_cnt_width    : 4;
        uint32_t gem_tsu                  : 1;
        uint32_t gem_phy_ident            : 1;
        uint32_t gem_dma_bus_width        : 2;
        uint32_t gem_mdc_clock_div        : 3;
        uint32_t gem_endian_swap_def      : 2;
        uint32_t gem_rx_pbuf_size_def     : 2;
        uint32_t gem_tx_pbuf_size_def     : 1;
        uint32_t gem_rx_buffer_length_def : 8;
        uint32_t gem_tsu_clk              : 1;
        uint32_t reserved                 : 3;
    };

    static_assert(sizeof(DESIGN_CFG5) == sizeof(uint32_t));

    struct register_map {
        core::device_register<uint32_t, NWCTRL> nwctrl;
        core::device_register<uint32_t, NWCFG> nwcfg;
        core::device_register<uint32_t, NWSR> nwsr;
        uint32_t reserved;
        core::device_register<uint32_t, DMACR> dmacr;
        core::device_register<uint32_t, TXSR> txsr;
        core::device_register<uint32_t, RXQBASE> rxqbase;
        core::device_register<uint32_t, TXQBASE> txqbase;
        core::device_register<uint32_t, RXSR> rxsr;
        core::device_register<uint32_t, ISR> isr;
        core::device_register<uint32_t, IER> ier;
        core::device_register<uint32_t, IDR> idr;
        core::device_register<uint32_t, IMR> imr;
        core::device_register<uint32_t, PHYMNTNC> phymntnc;
        core::device_register<uint32_t, RXPAUSE> rxpause;
        core::device_register<uint32_t, TXPAUSE> txpause;
        uint32_t reserved_1[16];
        core::device_register<uint32_t, HASHL> hashl;
        core::device_register<uint32_t, HASHH> hashh;
        core::device_register<uint32_t, LADDRL> laddr1l;
        core::device_register<uint32_t, LADDRH> laddr1h;
        core::device_register<uint32_t, LADDRL> laddr2l;
        core::device_register<uint32_t, LADDRH> laddr2h;
        core::device_register<uint32_t, LADDRL> laddr3l;
        core::device_register<uint32_t, LADDRH> laddr3h;
        core::device_register<uint32_t, LADDRL> laddr4l;
        core::device_register<uint32_t, LADDRH> laddr4h;
        core::device_register<uint32_t, MATCH> match1;
        core::device_register<uint32_t, MATCH> match2;
        core::device_register<uint32_t, MATCH> match3;
        core::device_register<uint32_t, MATCH> match4;
        core::device_register<uint32_t, WAKE_ON_LAN> wake_on_lan;
        core::device_register<uint32_t, STRETCH> stretch;
        core::device_register<uint32_t, STACKED_VLAN> stacked_vlan;
        core::device_register<uint32_t, TX_PFC_PAUSE> tx_pfc_pause;
        core::device_register<uint32_t, SPEC_ADDR1_MASK_BOT> spec_addr1_mask_bot;
        core::device_register<uint32_t, SPEC_ADDR1_MASK_TOP> spec_addr1_mask_top;
        uint32_t reserved_2[11];
        core::device_register<uint32_t, MODULE_ID> module_id;
        core::device_register<uint32_t, OCTTXL> octtxl;
        core::device_register<uint32_t, OCTTXH> octtxh;
        core::device_register<uint32_t, TXCNT> txcnt;
        core::device_register<uint32_t, TXBCCNT> txbccnt;
        core::device_register<uint32_t, TXMCCNT> txmccnt;
        core::device_register<uint32_t, TXPAUSECNT> txpausecnt;
        core::device_register<uint32_t, TX64CNT> tx64cnt;
        core::device_register<uint32_t, TX65CNT> tx65cnt;
        core::device_register<uint32_t, TX128CNT> tx128cnt;
        core::device_register<uint32_t, TX256CNT> tx256cnt;
        core::device_register<uint32_t, TX512CNT> tx512nt;
        core::device_register<uint32_t, TX1024CNT> tx1024cnt;
        uint32_t reserved_3;
        core::device_register<uint32_t, TXURUNCNT> txuruncnt;
        core::device_register<uint32_t, SNGLCOLL> snglcoll;
        core::device_register<uint32_t, MULTICOLL> multicoll;
        core::device_register<uint32_t, EXCESSCOLLCNT> excesscollcnt;
        core::device_register<uint32_t, LATECOLLCNT> latecollcnt;
        core::device_register<uint32_t, TXDEFERCNT> txdefercnt;
        core::device_register<uint32_t, TXCSENSECNT> txcsensecnt;
        core::device_register<uint32_t, OCTRXL> octrxl;
        core::device_register<uint32_t, OCTRXH> octrxh;
        core::device_register<uint32_t, RXCNT> rxcnt;
        core::device_register<uint32_t, RXBROADCNT> rxbroadcnt;
        core::device_register<uint32_t, RXMULTICNT> rxmulticnt;
        core::device_register<uint32_t, RXPAUSECNT> rxpausecnt;
        core::device_register<uint32_t, RX64CNT> rx64cnt;
        core::device_register<uint32_t, RX65CNT> rx65cnt;
        core::device_register<uint32_t, RX128CNT> rx128cnt;
        core::device_register<uint32_t, RX256CNT> rx256cnt;
        core::device_register<uint32_t, RX512CNT> rx512cnt;
        core::device_register<uint32_t, RX1024CNT> rx1024cnt;
        uint32_t reserved_4;
        core::device_register<uint32_t, RXUNDRCNT> rxundrcnt;
        core::device_register<uint32_t, RXOVRCNT> rxovrcnt;
        core::device_register<uint32_t, RXJABCNT> rxjabcnt;
        core::device_register<uint32_t, RXFCSCNT> rxfcscnt;
        core::device_register<uint32_t, RXLENGTHCNT> rxlengthcnt;
        core::device_register<uint32_t, RXSYMBCNT> rxsymbcnt;
        core::device_register<uint32_t, RXALIGNCNT> rxaligncnt;
        core::device_register<uint32_t, RXRESERRCNT> rxreserrcnt;
        core::device_register<uint32_t, RXORCNT> rxorcnt;
        core::device_register<uint32_t, RXIPCCNT> rxipccnt;
        core::device_register<uint32_t, RXTCPCCNT> rxtcpccnt;
        core::device_register<uint32_t, RXUDPCCNT> rxudpccnt;
        uint32_t reserved_5[52];
        core::device_register<uint32_t, DESIGN_CFG2> design_cfg2;
        core::device_register<uint32_t, DESIGN_CFG3> design_cfg3;
        core::device_register<uint32_t, DESIGN_CFG4> design_cfg4;
        core::device_register<uint32_t, DESIGN_CFG5> design_cfg5;
    };

#pragma pack(pop)

    struct settings {
        uint32_t cpu_1x_clock_speed;
        core::mac_address device_mac;
    };

    explicit cadence_gem(register_map* map);

    auto get_map() -> register_map*;

    auto initialize(const settings& s) -> bool;

    auto write(std::span<std::byte> data) -> std::ptrdiff_t override;
    auto read(std::span<std::byte> buffer) -> std::ptrdiff_t override;
private:
    //! Max MDIO interface clock frequency
    static constexpr uint32_t MAX_MDC_CLOCKF_FREQ_MHZ = 2'500'000U;

    auto init_controller() -> void;
    auto configure_controller(const settings& s) -> bool;
    auto clear_status_registers() -> void;
    auto disable_interrupts() -> void;
    auto find_optimal_mdc_divisor(uint32_t cpu_1x_clock) -> uint32_t;

    struct register_map* map_;
};

}    // namespace drivers
#endif    // DRIVERS_CADENCE_GEM_HPP
