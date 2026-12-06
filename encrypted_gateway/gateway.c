#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/skbuff.h>
#include <linux/ip.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/net.h>

static struct nf_hook_ops gateway_hook;

static unsigned int gateway_handler(
    void *priv,
    struct sk_buff *skb,
    const struct nf_hook_state *state)
{
    struct iphdr *ip_header;

    if (!skb)
        return NF_ACCEPT;

    if (!pskb_may_pull(skb, sizeof(struct iphdr)))
        return NF_ACCEPT;

    ip_header = ip_hdr(skb);

    if (!ip_header)
        return NF_ACCEPT;

    pr_info(
        "Gateway: Packet received | SRC: %pI4 | DST: %pI4 | PROTOCOL: %u | SIZE: %u\n",
        &ip_header->saddr,
        &ip_header->daddr,
        ip_header->protocol,
        skb->len);

    /*
     * Encryption will be implemented here.
     */

    return NF_ACCEPT;
}

static int __init gateway_init(void)
{
    pr_info("Encrypted Gateway: Initializing...\n");

    gateway_hook.hook = gateway_handler;

    gateway_hook.pf = NFPROTO_IPV4;

    gateway_hook.hooknum = NF_INET_LOCAL_OUT;

    gateway_hook.priority = NF_IP_PRI_FIRST;

    if (nf_register_net_hook(&init_net, &gateway_hook) < 0)
    {
        pr_err("Gateway: Failed to register Netfilter hook\n");
        return -1;
    }

    pr_info("Encrypted Gateway: Hook registered successfully\n");

    return 0;
}

static void __exit gateway_exit(void)
{
    nf_unregister_net_hook(&init_net, &gateway_hook);

    pr_info("Encrypted Gateway: Module unloaded\n");
}

module_init(gateway_init);
module_exit(gateway_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Mostafa");
MODULE_DESCRIPTION("Encrypted Ethernet Gateway");
MODULE_VERSION("1.0");