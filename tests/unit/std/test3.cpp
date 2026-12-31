//===---------------------------------------------------------------------===//
//	Copyright 2013,2016 Leaning Technlogies
//===----------------------------------------------------------------------===//

#include <tests.h>
#include <string>

void webMain()
{
#ifdef __ASMJS__
	// The short string is used in linear memory: the object is 12 bytes, 1 is
	// for the size and 1 for the terminator
	const size_t emptyCapacity = 10;
	const size_t shortCapacity = 10;
#else
	// There is no short string in genericjs: nothing is allocated for an empty
	// string and the first allocation is 16 bytes, 1 is for the terminator
	const size_t emptyCapacity = 0;
	const size_t shortCapacity = 15;
#endif
	std::string str;
	assertEqual(str.size(), 0u, "String empty construction 1/2");
	assertEqual(str.capacity(), emptyCapacity, "String empty construction 2/2");
	std::string str2("test");
	assertEqual(str2.size(), 4u, "String construction 1/2");
	assertEqual(str2.capacity(), shortCapacity, "String construction 2/2");
	str2.insert(0, "pre", 3);
	assertEqual(str2, std::string("pretest"), "String insertion 1/2");
	str2.insert(0, str2.data()+3, 4);
	assertEqual(str2, std::string("testpretest"), "String insertion 2/2");
	std::string a("BBBBB-CCC-");
	a.append("AAAAAA",6);
	assertEqual(a, std::string("BBBBB-CCC-AAAAAA"), "String concatenation");
}
