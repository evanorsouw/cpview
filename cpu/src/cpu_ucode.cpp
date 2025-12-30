
#include "ucode.h"

namespace cpview
{
	ucode ucode_reset()
	{
		return ucode()
			.alur(0).func("b").srch("alu").srcl("alu").srcf("alu")
			.clock({ "pc", "sph", "spl", "xh", "xl", "yh", "yl", "a", "b", "nz", "c", "v", "i", "e" })
			.next()
			.addr("pc").addroff(-2).addrinc(-1).busrd().clock("pc", "th")
			.next()
			.addr("pc").addrinc(1).busrd().clock("pc", "tl")
			.next()
			.addr("t").addrinc(1).busrd().load().clock("pc", "uaddr");
	}

	ucode ucode_irq()
	{
		return ucode()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sph", "spl")
			.alul("flg").func("a").aluoe()
			.next()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sph", "spl")
			.alul("pch").func("a").aluoe()
			.next()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sph", "spl")
			.alul("pcl").func("a").aluoe()
			.next()
			.addr("fffd").addroff(0).busrd().srch("h").clock("th")
			.next()
			.addr("fffd").addroff(-1).busrd().srcl("l").clock("tl")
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