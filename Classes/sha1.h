#ifndef __GeometryDash__sha1__
#define __GeometryDash__sha1__

// 2.011: the "smallsha1" helpers (sha1::calc @0x210a30, sha1::toHexString @0x210c30;
// the block transform is a local function @0x2107d0)
namespace sha1
{
	// hash is 20 bytes
	void calc(const void* src, const int bytelength, unsigned char* hash);
	// hexstring is 41 bytes (40 hex chars + terminator)
	void toHexString(const unsigned char* hash, char* hexstring);
}

#endif /* defined(__GeometryDash__sha1__) */
