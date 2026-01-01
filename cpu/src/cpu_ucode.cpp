
#include "ucode.h"

namespace cpview
{
	ucode ucode_reset()
	{
		return ucode()
			.alur(0).func("b").srcxh("alu").srcxl("alu").srcah("alu").srcal("alu").srcf("alu")
			.clock({ "xh", "xl", "yh", "yl", "a", "b", "nz", "c", "v"})
			.next()
			.addr("fffe").addrinc(1).busrd().srcah("bus").clock("pc", "th")
			.next()
			.addr("pc").addrinc(1).busrd().srcal("bus").clock("pc", "tl")
			.next()
			.addr("t").addrinc(1).busrd().load().clock("pc");
	}

	ucode ucode_irq()
	{
		return ucode()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sp", "e").clrirq()
			.alul("flg").func("a").aluoe()
			.next()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sp")
			.alul("pch").func("a").aluoe()
			.next()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sp")
			.alul("pcl").func("a").aluoe()
			.next()
			.addr("fffe").addroff(-2).busrd().srcah("bus").clock("th")
			.next()
			.addr("fffe").addroff(-1).busrd().srcal("bus").clock("tl")
			.next()
			.addr("t").addrinc(1).busrd().load().clock("pc");
	}

	/* @brief load stack pointer with literal value
	 * syntax:  mov sp,#1234
	 * bytes:   3
	 * cycles:  4
	 */
	ucode ucode_mov_sp_immediate()
	{
		return ucode()
			.addr("pc").busrd().addrinc(1).srcah("bus").clock("pc", "th")
			.next()
			.addr("pc").busrd().addrinc(1).srcal("bus").clock("pc", "tl")
			.next()
			.addr("t").clock("sp")
			.next()
			.addr("pc").addrinc(1).busrd().load().clock("pc");
	}

	ucode ucode_see()
	{
		return ucode()
			.addr("pc").addrinc(1).busrd().load().alur("-1").func("b").srcf("alu").clock("pc", "e");
	}

	ucode ucode_cle()
	{
		return ucode();
	}

	ucode ucode_nop()
	{
		return ucode()
			.addr("pc").addrinc(1).busrd().load().clock("pc", "uaddr");
	}

	ucode ucode_rti()
	{
		return ucode()
			.addr("sp").addrinc(1).busrd().srcal("bus").clock("sp", "tl")
			.next()
			.addr("sp").addrinc(1).busrd().srcah("bus").clock("sp", "th")
			.next()
			.addr("sp").addrinc(1).busrd().srcf("bus").clock({ "sp", "e", "nz", "c", "v" })
			.next()
			.addr("t").addroff(0).addrinc(1).busrd().load().clock("pc");
	}
}