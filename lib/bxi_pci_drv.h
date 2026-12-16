#ifndef _BXI_PCI_DRV_H
#define _BXI_PCI_DRV_H

#include <linux/can.h>

#ifdef __cplusplus
extern "C"
{
#endif

#define CANFD_DEVICE_NUM 7

typedef struct
{
    unsigned int bus;
    struct canfd_frame frame;
}canfd_packet __attribute__((__aligned__(8)));

typedef int (*canfd_rx_call)(void *arg, canfd_packet *msg);
typedef int (*canfd_event_call)(void *arg, int event); //TODO:event call(e.g.:tx failed)

/**
 * @brief bxi_pci_init
 * 
 * @param func canfd recv call func
 * @param arg user args
 * @param cpu [0...ncores], CPU affinity settings for the CANFD receiver function, -1 disable
 * @return -1 failed
 */
/* Status Register (SR) error state: Xilinx AXI CANFD ESTAT[8:7] + ERRWRN[6] */
#define BXI_PCI_ESTAT_MASK      0x03U
#define BXI_PCI_ESTAT_CONFIG    0x00U
#define BXI_PCI_ESTAT_ACTIVE    0x01U
#define BXI_PCI_ESTAT_BUS_OFF   0x02U
#define BXI_PCI_ESTAT_PASSIVE   0x03U
#define BXI_PCI_ERRWRN_FLAG     0x04U

/* Error Status Register (ESR) bit masks: Xilinx AXI CANFD */
#define BXI_PCI_ESR_CRCER       0x00000001U
#define BXI_PCI_ESR_FMER        0x00000002U
#define BXI_PCI_ESR_STER        0x00000004U
#define BXI_PCI_ESR_BERR        0x00000008U
#define BXI_PCI_ESR_ACKER       0x00000010U
#define BXI_PCI_ESR_F_CRCER     0x00000100U
#define BXI_PCI_ESR_F_FMER      0x00000200U
#define BXI_PCI_ESR_F_STER      0x00000400U
#define BXI_PCI_ESR_F_BERR      0x00000800U

typedef struct
{
    unsigned char tx_error_cnt;
    unsigned char rx_error_cnt;
    unsigned char error_state;
    unsigned char bus_off_seen; /* 自上次读取以来发生过 Bus-Off，读取后清零 */
    unsigned int esr_mask;
    unsigned int esr_event_cnt;
    unsigned int tx_send_err_cnt;
    unsigned int tx_hw_full_cnt;
    unsigned int tx_queue_full_cnt;
} bxi_pci_bus_stats_t;

#define BXI_PCI_LOG_ERROR 0
#define BXI_PCI_LOG_WARN  1
#define BXI_PCI_LOG_INFO  2
#define BXI_PCI_LOG_DEBUG 3

typedef void (*bxi_pci_log_cb)(int level, const char *msg);

int bxi_pci_init(canfd_rx_call func, void *arg, int cpu);
int canfd_send_packet(canfd_packet *packet, unsigned int num);
int bxi_pci_exit();
int bxi_pci_get_bus_stats(unsigned int bus, bxi_pci_bus_stats_t *out);
void bxi_pci_set_log_callback(bxi_pci_log_cb cb);

#define LED_R (1<<0)
#define LED_G (1<<1)
#define LED_B (1<<2)

int motor_pwr_set(unsigned int pwr);
int motor_pwr_get();
int fan_pwr_set(unsigned int pwr);
int led_rgb_set(unsigned int rgb);

#ifdef __cplusplus
}
#endif

#endif