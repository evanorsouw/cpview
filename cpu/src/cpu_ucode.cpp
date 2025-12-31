
#include "ucode.h"

namespace cpview
{
	ucode ucode_reset()
	{
		return ucode()
			.alur(0).func("b").srcxh("alu").srcxl("alu").srcah("alu").srcal("alu").srcf("alu")
			.clock({ "xh", "xl", "yh", "yl", "a", "b", "nz", "c", "v", "i", "e" })
			.next()
			.addr("fffe").addrinc(1).busrd().srcah("bus").clock("pc", "th")
			.next()
			.addr("pc").addrinc(1).busrd().srcal("bus").clock("pc", "tl")
			.next()
			.addr("t").addrinc(1).busrd().load().clock("pc", "uaddr");
	}

	ucode ucode_irq()
	{
		return ucode()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sp")
			.alul("flg").func("a").aluoe()
			.next()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sp")
			.alul("pch").func("a").aluoe()
			.next()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("spl")
			.alul("pcl").func("a").aluoe()
			.next()
			.addr("fffd").addroff(0).busrd().srcah("h").clock("th")
			.next()
			.addr("fffd").addroff(-1).busrd().srcal("l").clock("tl")
			.next()
			.addr("t").addrinc(1).busrd().load().clock("pc", "uaddr");
	}

	ucode ucode_nop()
	{
		return ucode()
			.addr("pc").addrinc(1).busrd().load().clock("pc", "uaddr");
	}

	ucode ucode_rti()
	{
		return ucode();
	}
}