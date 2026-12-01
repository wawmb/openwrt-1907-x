#include <stdio.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include "compat.h"

struct __map_if {
	void *map;
	void *map_next;
};

void *map = NULL;

struct __map_if *__if;
int fd = -1;

int maps_init(u32 addr){
	fd = open("/dev/mem", O_RDWR);
	if (unlikely(fd < 0)) {
		printf("Unable to open (/dev/mem)");
		goto err;
	}
	map = mmap(NULL, 0x1000, PROT_READ | PROT_WRITE, MAP_SHARED, fd, (u64)addr);
	return 0;
err:
	if (fd)
		close(fd);
	return -1;
}



// int main(int argc, char *argv[])
// {
// 	int ret;
// 	u8 board_value;
// 	int clean = 0;


// 	ret = maps_init(0x1ee0020);
// 	if (ret){
// 		printf("serdes init failed\n");
// 		return -1;
// 	}

// 	board_value = in_be32(map);
	
// 	printf("%x=%08x\n", 0x1ee0020, in_be32(map));

// 	if (map)
// 		munmap(map, 0x1000);

// 	if (fd)
// 		close(fd);
// 	return 0;
// }
#define MDEVICE_PATH "/dev/mem"
int main()
{
	int fd;
	void *ecc_base;

	fd = open(MDEVICE_PATH, O_RDWR);
	ecc_base = mmap(NULL, 0x1000, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0x1080000);

	printf("ddr_cfg=%x\n",in_be32(ecc_base+0x110));
	printf("DATA_ERR_INJECT_HI=%x\n",in_be32(ecc_base+0xe00));
	printf("DATA_ERR_INJECT_LO=%x\n",in_be32(ecc_base+0xe04));
	printf("ECC_ERR_INJECT=%x\n",in_be32(ecc_base+0xe08));
	printf("CAPTURE_DATA_HI=%x\n",in_be32(ecc_base+0xe20));
	printf("CAPTURE_DATA_LO=%x\n",in_be32(ecc_base+0xe24));
	printf("CAPTURE_ECC=%x\n",in_be32(ecc_base+0xe28));
	printf("ERR_DETECT=%x\n",in_be32(ecc_base+0xe40));
	printf("ERR_DISABLE=%x\n",in_be32(ecc_base+0xe44));
	printf("ERR_INT_EN=%x\n",in_be32(ecc_base+0xe48));
	printf("CAPTURE_ATTRIBUTES=%x\n",in_be32(ecc_base+0xe4c));
	printf("CAPTURE_ADDRESS=%x\n",in_be32(ecc_base+0xe50));
	printf("CAPTURE_EXT_ADDRES=%x\n",in_be32(ecc_base+0xe54));
	printf("ERR_SBE=%x\n",in_be32(ecc_base+0xe58));

	munmap(ecc_base, 0x1000);
	close(fd);
}