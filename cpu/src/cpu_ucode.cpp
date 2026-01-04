
#include "ucode.h"

namespace cpview
{
	ucode ucode_reset()
	{
		return ucode()
			.alur(0).func("b").srcxh("alu").srcxl("alu").srcah("alu").srcal("alu").srcf("alu")
			.addr("fffe").busrd().srcpc("bus").clock("pch")
			.clock({ "xh", "xl", "yh", "yl", "a", "b", "nz", "c", "v", "pch"})
			.next()
			.addr("fffe").addroff(1).busrd().srcpc("bus").clock("pcl")
			.next()
			.addr("pc").addrinc(1).busrd().load().clock("pch", "pcl");
	}

	ucode ucode_irq()
	{
		return ucode()
			.addr("sp").addroff(-1).addrinc(-1).buswr().nexte(0).clock("sph", "spl", "e")
			.alul("flg").func("a").aluoe()
			.next()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sph", "spl")
			.alul("pch").func("a").aluoe()
			.next()
			.addr("sp").addroff(-1).addrinc(-1).buswr().clock("sph", "spl")
			.alul("pcl").func("a").aluoe()
			.next()
			.addr("fffe").addroff(-2).busrd().srcpc("bus").clock("pch")
			.next()
			.addr("fffe").addroff(-1).busrd().srcpc("bus").clock("pcl")
			.next()
			.addr("pc").addrinc(1).busrd().load().clock("pch", "pcl");
	}

	/* @brief load stack pointer with literal value
	 * syntax:  mov sp,#1234
	 * bytes:   3
	 * cycles:  3
	 */
	ucode ucode_mov_sp_immediate()
	{
		return ucode()
			.addr("pc").busrd().addrinc(1).srcsp("bus").clock("pch", "pcl", "sph")
			.next()
			.addr("pc").busrd().addrinc(1).srcsp("bus").clock("pch", "pcl", "spl")
			.next()
			.addr("pc").addrinc(1).busrd().load().clock("pch", "pcl");
	}

	/* @brief continue execution at the specified address
	 * - load 16bit address from 
	 * - PC <= address
	 * - continue execution 
	 * syntax:  jmp $1234
	 * bytes:   3
	 * cycles:  3
	 */
	ucode ucode_jmp_absolute()
	{
		return ucode()
			.addr("pc").busrd().addrinc(1).srcah("bus").clock("pch", "pcl", "th")
			.next()
			.addr("pc").busrd().addrinc(1).srcal("bus").clock("pch", "pcl", "tl")
			.next()
			.addr("t").addrinc(1).busrd().load().clock("pch", "pcl");
	}

	/* @brief continue execution at the specified PC-relative address.
	 * An offset of 0 means continue execution right after this instruction.
	 * The offset is signed twos complement and runs from -32768 to 32767.
	 * - load 16 bit offset from code 
	 * - PC <= PC + offset
	 * - continue execution
	 * syntax:  jr -6
	 * bytes:   3
	 * cycles:  3
	 */
	ucode ucode_jr_relative()
	{
		return ucode()
			.addr("pc").busrd().addrinc(1).srcah("bus").clock("pch", "pcl", "th")
			.next()
			.addr("pc").busrd().addrinc(1).srcal("bus").clock("pch", "pcl", "tl")
			.next()
			.addr("pc").addroff("t").srcnext("ea").addrinc(1).busrd().load().clock("pch", "pcl");
	}

	/* @brief set interrupt enable flag
	 * syntax:  cle
	 * bytes:   1
	 * cycles:  1
	 */
	ucode ucode_see()
	{
		return ucode()
			.addr("pc").addrinc(1).busrd().load().nexte(1).srce("e").clock("pch", "pcl", "e");
	}

	/* @brief clear interrupt enable flag
	 * syntax:  cle
	 * bytes:   1
	 * cycles:  1
	 */
	ucode ucode_cle()
	{
		return ucode()
			.addr("pc").addrinc(1).busrd().load().nexte(0).srce("e").clock("pch", "pcl", "e");
	}

	/* @brief do nothing
	 * syntax:  nop
	 * bytes:   1
	 * cycles:  1
	 */
	ucode ucode_nop()
	{
		return ucode()
			.addr("pc").addrinc(1).busrd().load().clock("pch", "pcl", "uaddr");
	}

	/* @brief return from interrupt.
	 * - pop flags back into FLG register
	 * - pop return address into PC and continue execution.
	 * syntax: rti
	 * bytes:   1
	 * cycles:  4
	 */
	ucode ucode_rti()
	{
		return ucode()
			.addr("sp").addrinc(1).busrd().srcpc("bus").clock("sph","spl", "pcl")
			.next()
			.addr("sp").addrinc(1).busrd().srcpc("bus").clock("sph", "spl", "pch")
			.next()
			.addr("sp").addrinc(1).busrd().srcf("bus").clock({ "sph", "spl", "e", "nz", "c", "v" })
			.next()
			.addr("pc").addroff(0).addrinc(1).busrd().load().clock("pch", "pcl");
	}
}