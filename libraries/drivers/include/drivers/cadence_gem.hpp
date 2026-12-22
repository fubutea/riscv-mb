#ifndef DRIVERS_CADENCE_GEM_HPP
#define DRIVERS_CADENCE_GEM_HPP

#include <cstdint>

#include <osal/io_operations.hpp>
#include <osal/mac.hpp>
#include <osal/register.hpp>

namespace drivers {
/* Consult UG585 v1.14 p. 1324 */

class cadence_gem : public osal::io_operations {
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

    /*! \brief Module ID.
     */
    struct MODULE_ID {
        uint32_t module_revision : 16;
        uint32_t module_id       : 16;
    };

    static_assert(sizeof(MODULE_ID) == sizeof(uint32_t));

    /*! \brief Octets transmitted [47:32] in frame without error.
     */
    struct OCTTXH {
        uint32_t transmitted_octets : 16;
        uint32_t reserved           : 16;
    };

    static_assert(sizeof(OCTTXH) == sizeof(uint32_t));

    /*! \brief Pause frames transmitted.
     */
    struct TXPAUSECNT {
        uint32_t count    : 16;
        uint32_t reserved : 16;
    };

    static_assert(sizeof(TXPAUSECNT) == sizeof(uint32_t));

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

    /*! \brief Octests received [47:32].
     */
    struct OCTRXH {
        uint32_t received_octest : 16;
        uint32_t reserved        : 16;
    };

    /*! \brief Pause frames received.
     */
    struct RXPAUSECNT {
        uint32_t count    : 16;
        uint32_t reserved : 16;
    };

    static_assert(sizeof(RXPAUSECNT) == sizeof(uint32_t));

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
        osal::device_register<NWCTRL> nwctrl;
        osal::device_register<NWCFG> nwcfg;
        osal::device_register<NWSR> nwsr;
        uint32_t reserved;
        osal::device_register<DMACR> dmacr;
        osal::device_register<TXSR> txsr;
        osal::device_register<RXQBASE> rxqbase;
        osal::device_register<TXQBASE> txqbase;
        osal::device_register<RXSR> rxsr;
        osal::device_register<ISR> isr;
        osal::device_register<IER> ier;
        osal::device_register<IDR> idr;
        osal::device_register<IMR> imr;
        osal::device_register<PHYMNTNC> phymntnc;
        osal::device_register<RXPAUSE> rxpause;
        osal::device_register<TXPAUSE> txpause;
        uint32_t reserved_1[16];
        osal::device_register<uint32_t> hashl;
        osal::device_register<uint32_t> hashh;
        osal::device_register<uint32_t> laddr1l;
        osal::device_register<uint32_t> laddr1h;
        osal::device_register<uint32_t> laddr2l;
        osal::device_register<uint32_t> laddr2h;
        osal::device_register<uint32_t> laddr3l;
        osal::device_register<uint32_t> laddr3h;
        osal::device_register<uint32_t> laddr4l;
        osal::device_register<uint32_t> laddr4h;
        osal::device_register<MATCH> match1;
        osal::device_register<MATCH> match2;
        osal::device_register<MATCH> match3;
        osal::device_register<MATCH> match4;
        osal::device_register<WAKE_ON_LAN> wake_on_lan;
        osal::device_register<STRETCH> stretch;
        osal::device_register<STACKED_VLAN> stacked_vlan;
        osal::device_register<TX_PFC_PAUSE> tx_pfc_pause;
        osal::device_register<uint32_t> spec_addr1_mask_bot;
        osal::device_register<uint32_t> spec_addr1_mask_top;
        uint32_t reserved_2[11];
        osal::device_register<MODULE_ID> module_id;
        osal::device_register<uint32_t> octtxl;
        osal::device_register<OCTTXH> octtxh;
        osal::device_register<uint32_t> txcnt;
        osal::device_register<uint32_t> txbccnt;
        osal::device_register<uint32_t> txmccnt;
        osal::device_register<TXPAUSECNT> txpausecnt;
        osal::device_register<uint32_t> tx64cnt;
        osal::device_register<uint32_t> tx65cnt;
        osal::device_register<uint32_t> tx128cnt;
        osal::device_register<uint32_t> tx256cnt;
        osal::device_register<uint32_t> tx512nt;
        osal::device_register<uint32_t> tx1024cnt;
        uint32_t reserved_3;
        osal::device_register<uint32_t> txuruncnt;
        osal::device_register<SNGLCOLL> snglcoll;
        osal::device_register<MULTICOLL> multicoll;
        osal::device_register<EXCESSCOLLCNT> excesscollcnt;
        osal::device_register<LATECOLLCNT> latecollcnt;
        osal::device_register<TXDEFERCNT> txdefercnt;
        osal::device_register<TXCSENSECNT> txcsensecnt;
        osal::device_register<uint32_t> octrxl;
        osal::device_register<OCTRXH> octrxh;
        osal::device_register<uint32_t> rxcnt;
        osal::device_register<uint32_t> rxbroadcnt;
        osal::device_register<uint32_t> rxmulticnt;
        osal::device_register<RXPAUSECNT> rxpausecnt;
        osal::device_register<uint32_t> rx64cnt;
        osal::device_register<uint32_t> rx65cnt;
        osal::device_register<uint32_t> rx128cnt;
        osal::device_register<uint32_t> rx256cnt;
        osal::device_register<uint32_t> rx512cnt;
        osal::device_register<uint32_t> rx1024cnt;
        uint32_t reserved_4;
        osal::device_register<RXUNDRCNT> rxundrcnt;
        osal::device_register<RXOVRCNT> rxovrcnt;
        osal::device_register<RXJABCNT> rxjabcnt;
        osal::device_register<RXFCSCNT> rxfcscnt;
        osal::device_register<RXLENGTHCNT> rxlengthcnt;
        osal::device_register<RXSYMBCNT> rxsymbcnt;
        osal::device_register<RXALIGNCNT> rxaligncnt;
        osal::device_register<RXRESERRCNT> rxreserrcnt;
        osal::device_register<RXORCNT> rxorcnt;
        osal::device_register<RXIPCCNT> rxipccnt;
        osal::device_register<RXTCPCCNT> rxtcpccnt;
        osal::device_register<RXUDPCCNT> rxudpccnt;
        uint32_t reserved_5[52];
        osal::device_register<DESIGN_CFG2> design_cfg2;
        osal::device_register<DESIGN_CFG3> design_cfg3;
        osal::device_register<DESIGN_CFG4> design_cfg4;
        osal::device_register<DESIGN_CFG5> design_cfg5;
    };

#pragma pack(pop)

    struct settings {
        uint32_t cpu_1x_clock_speed;
        osal::mac_address device_mac;
    };

    explicit cadence_gem(register_map* map);

    ~cadence_gem() override = default;

    auto get_map() -> register_map*;

    auto initialize(const settings& s) -> bool;

    auto write(std::span<const std::byte> data,
               osal::nanoseconds timeout = osal::nanoseconds::zero()) -> io_result override;

    auto read(std::span<std::byte> buffer, osal::nanoseconds timeout = osal::nanoseconds::zero())
        -> io_result override;
private:
    //! Max MDIO interface clock frequency
    static constexpr uint32_t MAX_MDC_CLOCKF_FREQ_MHZ = 2'500'000U;

    auto init_controller() -> void;
    auto configure_controller(const settings& s) -> bool;
    auto configure_phy() -> bool;
    auto clear_status_registers() -> void;
    auto disable_interrupts() -> void;
    auto find_optimal_mdc_divisor(uint32_t cpu_1x_clock) -> uint32_t;

    auto mdio_read() -> void;
    auto mdio_write() -> void;

    struct register_map* map_;
};

}    // namespace drivers
#endif    // DRIVERS_CADENCE_GEM_HPP
