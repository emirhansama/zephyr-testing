#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("\n");
    printk("==============================\n");
    printk("Zephyr Ethernet Ping Test\n");
    printk("==============================\n");

    printk("Local IP : %s\n",
           CONFIG_NET_CONFIG_MY_IPV4_ADDR);

    printk("Peer IP  : %s\n",
           CONFIG_NET_CONFIG_PEER_IPV4_ADDR);

    printk("Netmask  : %s\n",
           CONFIG_NET_CONFIG_MY_IPV4_NETMASK);

    printk("==============================\n");

    return 0;
}