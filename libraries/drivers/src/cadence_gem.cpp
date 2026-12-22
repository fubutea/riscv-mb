#include <array>
#include <cstdint>

#include <osal/mac.hpp>

#include "drivers/cadence_gem.hpp"

namespace drivers {

cadence_gem::cadence_gem(register_map* map) : map_(map) { }

auto cadence_gem::get_map() -> register_map* {
    return map_;
}

auto cadence_gem::initialize(const settings& s) -> bool {
    init_controller();
    if(!configure_controller(s)) {
        return false;
    }

    configure_phy();

    return false;
}

auto cadence_gem::init_controller() -> void {
    // clear network control register
    NWCTRL nwctrl {};
    map_->nwctrl.write_bits(nwctrl);
    // clear statistics register
    nwctrl.statistics_clear = 1U;
    map_->nwctrl.write_bits(nwctrl);

    clear_status_registers();
    disable_interrupts();

    // clear buffer queues
    map_->rxqbase.write(0x0U);
    map_->txqbase.write(0x0U);
}

auto cadence_gem::configure_controller(const settings& s) -> bool {
    const uint32_t clock_div = find_optimal_mdc_divisor(s.cpu_1x_clock_speed);
    if(clock_div == 0)
        return false;

    NWCFG nwcfg {.speed                 = 1,
                 .full_duplex_enable    = 1,
                 .nvlan_discard_mask    = 0,
                 .reserved              = 0,
                 .copy_all_enable       = 0,
                 .bcast_disable         = 0,
                 .mcast_hash_enable     = 0,
                 .ucast_hash_enable     = 0,
                 .enable_rx_1536        = 0,
                 .ext_addr_match_enable = 0,
                 .gigabit_mode_enable   = 1,
                 .pcs_select            = 0,
                 .retry_test_enable     = 0,
                 .pause_en              = 1,
                 .recv_buf_offset       = 0,
                 .length_err_discard    = 0,
                 .fcs_remove            = 0,
                 .mdc_clock_div         = clock_div & 0b111,
                 .dbus_width            = 0,
                 .pause_copy_disable    = 0,
                 .rx_csum_enable        = 1,
                 .hdrx_en               = 0,
                 .fcs_ignore            = 0,
                 .sgmii_enable          = 0,
                 .ipg_stretch_enable    = 0,
                 .bad_preamble_enable   = 0,
                 .ignore_ipg_rx_err     = 0,
                 .unidir_en             = 0};
    map_->nwcfg.write_bits(nwcfg);

    // set MAC address
    const std::array<uint8_t, 6U>& mac = s.device_mac.octets();
    const uint32_t spec_addr1_bot =
        static_cast<uint32_t>(mac[0] | (mac[1] << 8U) | (mac[2] << 16U) | (mac[3] << 24U));

    const uint32_t spec_addr1_top = static_cast<uint32_t>(mac[4] | (mac[5] << 8U));

    map_->spec_addr1_mask_bot.write(spec_addr1_bot);
    map_->spec_addr1_mask_top.write(spec_addr1_top);

    // program DMA configuration register
    DMACR dmacr {};
    dmacr.burst_length        = 0x10;    // For higher performance
    dmacr.rx_size             = 0b11;    // Use full configured addressable space (8kB)
    dmacr.tx_size             = 0b1;     // Use full configured addressable space (1kB)
    dmacr.checksum_offloading = 0b1;
    map_->dmacr.write_bits(dmacr);

    NWCTRL nwctrl {};
    nwctrl.management_port_enable = 0b1;
    nwctrl.rx_enable              = 0b1;
    nwctrl.tx_enable              = 0b1;
    map_->nwctrl.write_bits(nwctrl);

    return true;
}

auto cadence_gem::configure_phy() -> bool {
    // wait for idle
    while(map_->nwsr.read_bits().phy_mgmt_idle != 1) { }
    return true;
}

auto cadence_gem::clear_status_registers() -> void {
    TXSR txsr {.used_bit_read        = 1,
               .frame_rx             = 1,
               .retry_limit_exceeded = 1,
               .tx_go                = 1,
               .tx_frame_corruption  = 1,
               .tx_complete          = 1,
               .tx_underrun          = 1,
               .late_collision       = 1,
               .hresp_no_ok          = 1,
               .reserved             = {}

    };
    map_->txsr.write_bits(txsr);

    RXSR rxsr {.buffer_not_available = 1,
               .frame_received       = 1,
               .receive_overrun      = 1,
               .hresp_not_ok         = 1,
               .reserved             = {}};
    map_->rxsr.write_bits(rxsr);
}

auto cadence_gem::disable_interrupts() -> void {
    IDR idr {.mgmt_frame_sent         = 1,
             .receive_complete        = 1,
             .rx_used_bit_read        = 1,
             .tx_used_bit_read        = 1,
             .tx_buffer_underrun      = 1,
             .retry_limit_exceeded    = 1,
             .tx_frame_corruption     = 1,
             .tx_complete             = 1,
             .reserved_1              = {},
             .link_change             = 1,
             .rx_overrun              = 1,
             .hresp_not_ok            = 1,
             .pause_frame_nonzero     = 1,
             .pause_time_zero         = 1,
             .pause_frame_transmitted = 1,
             .external_interrupt      = 1,
             .auto_neg_complete       = 1,
             .partner_pg_rx           = 1,
             .reserved_2              = {},
             .tsu_sec_increment       = 1,
             .reserved_3              = {}};
    map_->idr.write_bits(idr);
}

auto cadence_gem::find_optimal_mdc_divisor(const uint32_t cpu_1x_clock) -> uint32_t {
    struct mdc_freq_map {
        uint32_t divisor;
        uint32_t max_clock_speed;
    };

    static constexpr std::array<mdc_freq_map, 8U> mapping {{
        {8, 20'000'000},
        {16, 40'000'000},
        {32, 80'000'000},
        {48, 120'000'000},
        {64, 160'000'000},
        {96, 240'000'000},
        {128, 320'000'000},
        {224, 540'000'000},
    }};

    for(auto entry: mapping) {
        if(entry.max_clock_speed <= cpu_1x_clock) {
            return entry.divisor;
        }
    }

    return 0;
}

auto cadence_gem::write(std::span<std::byte> data) -> std::ptrdiff_t {
    (void) data;
    return 0;
}

auto cadence_gem::read(std::span<std::byte> buffer) -> std::ptrdiff_t {
    (void) buffer;
    return 0;
}

}    // namespace drivers
