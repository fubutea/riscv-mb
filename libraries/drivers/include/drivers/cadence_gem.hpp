#ifndef DRIVERS_CADENCE_GEM_HPP
#define DRIVERS_CADENCE_GEM_HPP

#include <cstdint>
#include <stdint.h>

#include <sys/register.hpp>

namespace drivers {

class cadence_gem {
public:
#pragma pack(push, 1)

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

    struct NWCFG {
        uint32_t speed_100_enable      : 1;
        uint32_t full_duplex_enable    : 1;
        uint32_t nvlan_discard_mask    : 1;
        uint32_t reserved              : 1;
        uint32_t copy_all_enable       : 1;
        uint32_t bcast_disable         : 1;
        uint32_t mcast_hash_enable     : 1;
        uint32_t ucast_hash_enable     : 1;
        uint32_t enable_rx_1536        : 1;
        uint32_t ext_addr_match_enable : 1;
        uint32_t speed_1000_enable     : 1;
        uint32_t pcs_select            : 1;
        uint32_t retry_test_enable     : 1;
        uint32_t pause_en : 1 uint32_t recv_buf_offset : 2;
        uint32_t length_err_discard                    : 1;
        uint32_t fcs_remove                            : 1;
        uint32_t mdc_clock_div                         : 3;
        uint32_t dbus_width                            : 22;
        uint32_t pause_copy_disable                    : 1;
        uint32_t rx_csum_enable                        : 1;
        uint32_t hdrx_en                               : 1;
        uint32_t fcs_ignore                            : 1;
        uint32_t sgmii_enable                          : 1;
        uint32_t ipg_stretch_enable                    : 1;
        uint32_t bad_preamble_enable                   : 1;
        uint32_t ignore_ipg_rx_err                     : 1;
        uint32_t unidir_en                             : 1;
    };

    static_assert(sizeof(NWCFG) == sizeof(uint32_t));

    struct NWSR { };

    static_assert(sizeof(NWSR) == sizeof(uint32_t));

    struct DMACR { };

    static_assert(sizeof(DMACR) == sizeof(uint32_t));

    struct TXSR { };

    static_assert(sizeof(TXSR) == sizeof(uint32_t));

    struct RXQBASE { };

    static_assert(sizeof(RXQBASE) == sizeof(uint32_t));

    struct TXQBASE { };

    static_assert(sizeof(TXQBASE) == sizeof(uint32_t));

    struct RXSR { };

    static_assert(sizeof(RXSR) == sizeof(uint32_t));

    struct ISR { };

    static_assert(sizeof(ISR) == sizeof(uint32_t));

    struct IER { };

    static_assert(sizeof(IER) == sizeof(uint32_t));

    struct IDR { };

    static_assert(sizeof(IDR) == sizeof(uint32_t));

    struct IMR { };

    static_assert(sizeof(IMR) == sizeof(uint32_t));

    struct PHYMNTNC { };

    static_assert(sizeof(PHYMNTNC) == sizeof(uint32_t));

    struct RXPAUSE { };

    static_assert(sizeof(RXPAUSE) == sizeof(uint32_t));

    struct TXPAUSE { };

    static_assert(sizeof(TXPAUSE) == sizeof(uint32_t));

    struct HASHL { };

    static_assert(sizeof(HASHL) == sizeof(uint32_t));

    struct HASHH { };

    static_assert(sizeof(HASHH) == sizeof(uint32_t));

    struct LADDR1L { };

    static_assert(sizeof(LADDR1L) == sizeof(uint32_t));

    struct LADDR1H { };

    static_assert(sizeof(LADDR1H) == sizeof(uint32_t));

    struct LADDR2L { };

    static_assert(sizeof(LADDR2L) == sizeof(uint32_t));

    struct LADDR2H { };

    static_assert(sizeof(LADDR2H) == sizeof(uint32_t));

    struct LADDR3L { };

    static_assert(sizeof(LADDR3L) == sizeof(uint32_t));

    struct LADDR3H { };

    static_assert(sizeof(LADDR3H) == sizeof(uint32_t));

    struct LADDR4L { };

    static_assert(sizeof(LADDR4L) == sizeof(uint32_t));

    struct LADDR4H { };

    static_assert(sizeof(LADDR4H) == sizeof(uint32_t));

    struct MATCH1 { };

    static_assert(sizeof(MATCH1) == sizeof(uint32_t));

    struct MATCH2 { };

    static_assert(sizeof(MATCH2) == sizeof(uint32_t));

    struct MATCH3 { };

    static_assert(sizeof(MATCH3) == sizeof(uint32_t));

    struct MATCH4 { };

    static_assert(sizeof(MATCH4) == sizeof(uint32_t));

    struct WAKE_ON_LAN { };

    static_assert(sizeof(WAKE_ON_LAN) == sizeof(uint32_t));

    struct STRETCH { };

    static_assert(sizeof(STRETCH) == sizeof(uint32_t));

    struct STACKED_VLAN { };

    static_assert(sizeof(STACKED_VLAN) == sizeof(uint32_t));

    struct TX_PFC_PAUSE { };

    static_assert(sizeof(TX_PFC_PAUSE) == sizeof(uint32_t));

    struct SPEC_ADDR1_MASK_BOT { };

    static_assert(sizeof(SPEC_ADDR1_MASK_BOT) == sizeof(uint32_t));

    struct SPEC_ADDR1_MASK_TOP { };

    static_assert(sizeof(SPEC_ADDR1_MASK_TOP) == sizeof(uint32_t));

    struct MODULE_ID { };

    static_assert(sizeof(MODULE_ID) == sizeof(uint32_t));

    struct OCTTXL { };

    static_assert(sizeof(OCTTXL) == sizeof(uint32_t));

    struct OCTTXH { };

    static_assert(sizeof(OCTTXH) == sizeof(uint32_t));

    struct TXCNT { };

    static_assert(sizeof(TXCNT) == sizeof(uint32_t));

    struct TXBCCNT { };

    static_assert(sizeof(TXBCCNT) == sizeof(uint32_t));

    struct TXMCCNT { };

    static_assert(sizeof(TXMCCNT) == sizeof(uint32_t));

    struct TXPAUSECNT { };

    static_assert(sizeof(TXPAUSECNT) == sizeof(uint32_t));

    struct TX64CNT { };

    static_assert(sizeof(TX64CNT) == sizeof(uint32_t));

    struct TX65CNT { };

    static_assert(sizeof(TX65CNT) == sizeof(uint32_t));

    struct TX128CNT { };

    static_assert(sizeof(TX128CNT) == sizeof(uint32_t));

    struct TX128CNT { };

    static_assert(sizeof(TX128CNT) == sizeof(uint32_t));

    struct TX256CNT { };

    static_assert(sizeof(TX256CNT) == sizeof(uint32_t));

    struct TX512CNT { };

    static_assert(sizeof(TX512CNT) == sizeof(uint32_t));

    struct TX1024CNT { };

    static_assert(sizeof(TX1024CNT) == sizeof(uint32_t));

    struct TXURUNCNT { };

    static_assert(sizeof(TXURUNCNT) == sizeof(uint32_t));

    struct SNGLCOLL { };

    static_assert(sizeof(SNGLCOLL) == sizeof(uint32_t));

    struct MULTICOLL { };

    static_assert(sizeof(MULTICOLL) == sizeof(uint32_t));

    struct EXCESSCOLLCNT { };

    static_assert(sizeof(EXCESSCOLLCNT) == sizeof(uint32_t));

    struct LATECOLLCNT { };

    static_assert(sizeof(LATECOLLCNT) == sizeof(uint32_t));

    struct TXDEFERCNT { };

    static_assert(sizeof(TXDEFERCNT) == sizeof(uint32_t));

    struct TXCSENSECNT { };

    static_assert(sizeof(TXCSENSECNT) == sizeof(uint32_t));

    struct OCTRXL { };

    static_assert(sizeof(OCTRXL) == sizeof(uint32_t));

    struct OCTRXH { };

    static_assert(sizeof(OCTRXH) == sizeof(uint32_t));

    struct RXCNT { };

    static_assert(sizeof(RXCNT) == sizeof(uint32_t));

    struct RXBROADCNT { };

    static_assert(sizeof(RXBROADCNT) == sizeof(uint32_t));

    struct RXMULTICNT { };

    static_assert(sizeof(RXMULTICNT) == sizeof(uint32_t));

    struct RXPAUSECNT { };

    static_assert(sizeof(RXPAUSECNT) == sizeof(uint32_t));

    struct RX64CNT { };

    static_assert(sizeof(RX64CNT) == sizeof(uint32_t));

    struct RX65CNT { };

    static_assert(sizeof(RX65CNT) == sizeof(uint32_t));

    struct RX128CNT { };

    static_assert(sizeof(RX128CNT) == sizeof(uint32_t));

    struct RX256CNT { };

    static_assert(sizeof(RX256CNT) == sizeof(uint32_t));

    struct RX512CNT { };

    static_assert(sizeof(RX512CNT) == sizeof(uint32_t));

    struct RX1024CNT { };

    static_assert(sizeof(RX1024CNT) == sizeof(uint32_t));

    struct RXUNDRCNT { };

    static_assert(sizeof(RXUNDRCNT) == sizeof(uint32_t));

    struct RXOVRCNT { };

    static_assert(sizeof(RXOVRCNT) == sizeof(uint32_t));

    struct RXJABCNT { };

    static_assert(sizeof(RXJABCNT) == sizeof(uint32_t));

    struct RXFCSCNT { };

    static_assert(sizeof(RXFCSCNT) == sizeof(uint32_t));

    struct RXLENGTHCNT { };

    static_assert(sizeof(RXLENGTHCNT) == sizeof(uint32_t));

    struct RXSYMBCNT { };

    static_assert(sizeof(RXSYMBCNT) == sizeof(uint32_t));

    struct RXALIGNCNT { };

    static_assert(sizeof(RXALIGNCNT) == sizeof(uint32_t));

    struct RXRESERRCNT { };

    static_assert(sizeof(RXRESERRCNT) == sizeof(uint32_t));

    struct RXORCNT { };

    static_assert(sizeof(RXORCNT) == sizeof(uint32_t));

    struct RXIPCCNT { };

    static_assert(sizeof(RXIPCCNT) == sizeof(uint32_t));

    struct RXTCPCCN { };

    static_assert(sizeof(RXTCPCCN) == sizeof(uint32_t));

    struct RXUDPCCNT { };

    static_assert(sizeof(RXUDPCCNT) == sizeof(uint32_t));

    struct DESIGN_CFG2 { };

    static_assert(sizeof(DESIGN_CFG2) == sizeof(uint32_t));

    struct DESIGN_CFG3 { };

    static_assert(sizeof(DESIGN_CFG3) == sizeof(uint32_t));

    struct DESIGN_CFG4 { };

    static_assert(sizeof(DESIGN_CFG4) == sizeof(uint32_t));

    struct DESIGN_CFG5 { };

    static_assert(sizeof(DESIGN_CFG5) == sizeof(uint32_t));

    struct register_map {
        device_register<uint32_t, NWCTRL> nwctrl;
        device_register<uint32_t, NWCFG> nwcfg;
        device_register<uint32_t, NWSR> nwsr;
        uint32_t reserved;
        device_register<uint32_t, DMACR> dmacr;
        device_register<uint32_t, TXSR> txsr;
        device_register<uint32_t, RXQBASE> rxqbase;
        device_register<uint32_t, TXQBASE> txqbase;
        device_register<uint32_t, RXSR> rxsr;
        device_register<uint32_t, ISR> isr;
        device_register<uint32_t, IER> ier;
        device_register<uint32_t, IDR> idr;
        device_register<uint32_t, IMR> imr;
        device_register<uint32_t, PHYMNTNC> phymntnc;
        device_register<uint32_t, RXPAUSE> rxpause;
        device_register<uint32_t, TXPAUSE> txpause;
        uint32_t reserved_1[16];
        device_register<uint32_t, HASHL> hashl;
        device_register<uint32_t, HASHH> hashh;
        device_register<uint32_t, LADDR1L> laddr1l;
        device_register<uint32_t, LADDR1H> laddr1h;
        device_register<uint32_t, LADDR2L> laddr2l;
        device_register<uint32_t, LADDR2H> laddr2h;
        device_register<uint32_t, LADDR3L> laddr3l;
        device_register<uint32_t, LADDR3H> laddr3h;
        device_register<uint32_t, LADDR4L> laddr4l;
        device_register<uint32_t, LADDR4H> laddr4h;
        device_register<uint32_t, MATCH1> match1;
        device_register<uint32_t, MATCH2> match2;
        device_register<uint32_t, MATCH3> match3;
        device_register<uint32_t, MATCH4> match4;
        device_register<uint32_t, WAKE_ON_LAN> wake_on_lan;
        device_register<uint32_t, STRETCH> stretch;
        device_register<uint32_t, STACKED_VLAN> stacked_vlan;
        device_register<uint32_t, TX_PFC_PAUSE> tx_pfc_pause;
        device_register<uint32_t, SPEC_ADDR1_MASK_BOT> spec_addr1_mask_bot;
        device_register<uint32_t, SPEC_ADDR1_MASK_TOP> spec_addr1_mask_top;
        uint32_t reserved_2[11];
        device_register<uint32_t, MODULE_ID> module_id;
        device_register<uint32_t, OCTTXL> octtxl;
        device_register<uint32_t, OCTTXH> octtxh;
        device_register<uint32_t, TXCNT> txcnt;
        device_register<uint32_t, TXBCCNT> txbccnt;
        device_register<uint32_t, TXMCCNT> txmccnt;
        device_register<uint32_t, TXPAUSECNT> txpausecnt;
        device_register<uint32_t, TX64CNT> tx64cnt;
        device_register<uint32_t, TX65CNT> tx65cnt;
        device_register<uint32_t, TX128CNT> tx128cnt;
        device_register<uint32_t, TX256CNT> tx256cnt;
        device_register<uint32_t, TX512CNT> tx512nt;
        device_register<uint32_t, TX1024CNT> tx1024cnt;
        uint32_t reserved_3;
        device_register<uint32_t, TXURUNCNT> txuruncnt;
        device_register<uint32_t, SNGLCOLL> snglcoll;
        device_register<uint32_t, MULTICOLL> multicoll;
        device_register<uint32_t, EXCESSCOLCNT> excesscollcnt;
        device_register<uint32_t, LATECOLLCNT> latecollcnt;
        device_register<uint32_t, TXDEFERCNT> txdefercnt;
        device_register<uint32_t, TXCSENSECNT> txcsensecnt;
        device_register<uint32_t, OCTRXL> octrxl;
        device_register<uint32_t, OCTRXH> octrxh;
        device_register<uint32_t, RXCNT> rxcnt;
        device_register<uint32_t, RXBROADCNT> rxbroadcnt;
        device_register<uint32_t, RXMULTICNT> rxmulticnt;
        device_register<uint32_t, RXPAUSECNT> rxpausecnt;
        device_register<uint32_t, RX64CNT> rx64cnt;
        device_register<uint32_t, RX65CNT> rx65cnt;
        device_register<uint32_t, RX128CNT> rx128cnt;
        device_register<uint32_t, RX256CNT> rx256cnt;
        device_register<uint32_t, RX512CNT> rx512cnt;
        device_register<uint32_t, RX1024CNT> rx1024cnt;
        uint32_t reserved_4;
        device_register<uint32_t, RXUNDRCNT> rxundrcnt;
        device_register<uint32_t, RXOVRCNT> rxovrcnt;
        device_register<uint32_t, RXJABCNT> rxjabcnt;
        device_register<uint32_t, RXFCSCNT> rxfcscnt;
        device_register<uint32_t, RXLENGTH> rxlengthcnt;
        device_register<uint32_t, RXSYMBCNT> rxsymbcnt;
        device_register<uint32_t, RXALIGNCNT> rxaligncnt;
        device_register<uint32_t, RXRESERRCNT> rxreserrcnt;
        device_register<uint32_t, RXORCNT> rxorcnt;
        device_register<uint32_t, RXIPCCNT> rxipccnt;
        device_register<uint32_t, RXTCPCCN> rxtcpccn;
        device_register<uint32_t, RXUDPCCN> rxudpccn;
        uint32_t reserved[52];
        device_register<uint32_t, DESIGN_CFG2> design_cfg2;
        device_register<uint32_t, DESIGN_CFG3> design_cfg3;
        device_register<uint32_t, DESIGN_CFG4> design_cfg4;
        device_register<uint32_t, DESIGN_CFG5> design_cfg5;
    };

#pragma pack(pop)

    explicit cadence_gem(register_map* map);
    auto get_map() -> register_map*;
private:
};

}    // namespace drivers
#endif    // DRIVERS_CADENCE_GEM_HPP
