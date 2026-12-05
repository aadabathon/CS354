 // Main File:        testNNN.c where N is a digit 0-9
 // This File:        p3Heap.c
 // Other Files:      N/A
 // Semester:         CS 354 Lecture 002 Fall 2026
 // Grade Group:      GG9
 // Instructor:       Hina Mahmood
 //
 // Author:           Adam Shebani
 // Email:            ashebani@wisc.edu
 // CS Login:         ashebani
 //
 /////////////////////////// REQUIRED -- WORK LOG  /////////////////////////////
 // I started P3A at around 18:00 on the day it was due
 // I read the instructions and read up on the material, then
 // I took a shower and ate dinner, by the time that was done,
 // it was around 20:00, I began coding at this point.
 // Finish programming Alloc() at around 21:15, it wasn't so bad much of the 
 // time was spent implementing the split case. I will now begin debugging and 
 // the final validation before submission. There were a few syntax errors,
 // but no logical errors thankfully. make partA is now completely clean. 
 // fixed some formatting issues and then 
 // I submitted before the due date. - Adam Shebani
 // 
 // I STARTED P3B at around 12:52 PM, much earlier than normal because of the
 // brewer game tonight. I reviewed my notes for about 20 minutes and then 
 // began programming. I finished programming around 2:20, so I really only
 // programmed for around 70 minutes. I will now begin debugging and running
 // the teset cases. I think that the free_block() was a bit easier to implement
 // than alloc() but we will see after debugging. Ok so there were some syntax
 // errors to clean up, after that there was one logical bug: when moving the
 // backward, i never added the previous block's size, so the footer would get 
 // get written in the wrong place. after that my code passed all the tests
 // cases and:
 // I submitted before the due date. - Adam Shebani
 //////////////////// REQUIRED -- OTHER SOURCES OF HELP ////////////////////////
 // You MUST document all other sources of help for every project.
 // Persons:          N/A
 // Online sources:   canvas and notes.
 //
 //
 // AI chats:         I CHOOSE NOT TO USE LLMs FOR THIS CLASS
 //
 //////////////////////////// 80 columns wide ////////////////////////////////// 

/////////////////////////////////////////////////////////////////////////////
//
// Copyright 2020-2026 Deb Deppeler based on work by Jim Skrentny
// Posting or sharing this file is prohibited, including any changes.
// Used with permission, CS354 FALL 2026, Hina Mahmood
//
/////////////////////////////////////////////////////////////////////////////

#include <unistd.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <string.h>
#include "p3Heap.h"
#include <stdint.h>
/*
 * This structure serves as the header for each allocated and free block.
 * It also serves as the footer for each free block.
 */
typedef struct blockHeader {           

    /*
     * 1) The size of each heap block must be a multiple of 8
     * 2) Heap blocks have blockHeaders that contain size and status bits
     * 3) Free heap blocks contain a footer, but we can use the blockHeader 
     *
     * All heap blocks have a blockHeader with size and status
     * Free heap blocks have a blockHeader as its footer with size only
     *
     * Status is stored using the two least significant bits
     *   Bit0 => least significant bit, last bit
     *   Bit0 == 0 => free block
     *   Bit0 == 1 => allocated block
     *
     *   Bit1 => second last bit 
     *   Bit1 == 0 => previous block is free
     *   Bit1 == 1 => previous block is allocated
     * 
     * Start Heap: 
     *  The blockHeader for the first block of heap is after skipping 4 bytes.
     *  This ensures alignment requirements can be met.
     * 
     * End Mark: 
     *  The end of the available memory is indicated using a size_status of 1.
     * 
     * Examples:
     * 
     * 1. Allocated block of size 24 bytes:
     *    Allocated Block Header:
     *      If the previous block is free      p-bit=0 size_status would be 25
     *      If the previous block is allocated p-bit=1 size_status would be 27
     * 
     * 2. Free block of size 24 bytes:
     *    Free Block Header:
     *      If the previous block is free      p-bit=0 size_status would be 24
     *      If the previous block is allocated p-bit=1 size_status would be 26
     *    Free Block Footer:
     *      size_status should be 24
     */
    int size_status; //32 bit integer -> 31:3: size, 2:0, xpa

} blockHeader;         

/* Global variable - DO NOT CHANGE NAME or TYPE. 
 * It must point to the first block in the heap and is set by init_heap()
 * i.e., the block at the lowest address.
 */
blockHeader *heap_start = NULL;     

/* Size of heap allocation padded to round to the nearest page size.
 */
int alloc_size;

/*
 * Additional global variables may be added as needed below
 */

#define A_BIT (1 << 0)   // this block allocated
#define P_BIT (1 << 1)    // previous block allocated



/* 
 * Function for allocating 'size' bytes of heap memory.
 * Argument size: requested size for the payload
 * Returns address of allocated block (payload) on success.
 * Returns NULL on failure.
 *
 * This function must:
 * - Check size - Return NULL if size < 1 
 * - Determine block size rounding up to a multiple of 8 
 *   and possibly add padding as a result.
 *
 * - Use BEST-FIT PLACEMENT POLICY to chose a free block
 *
 * - If the BEST-FIT block that is found is exact size match
 *   - 1. Update all heap blocks as needed for any affected blocks
 *   - 2. Return the address of the allocated block payload
 *
 * - If the BEST-FIT block that is found is large enough to split 
 *   - 1. SPLIT the free block into two valid heap blocks:
 *         1. an allocated block
 *         2. a free block
 *         NOTE: both blocks must meet heap block requirements 
 *       - Update all heap block header(s) and footer(s) 
 *              as needed for any affected blocks.
 *   - 2. Return the address of the allocated block payload
 *
 *   Return NULL if unable to find and allocate block of required size
 *
 * Note: payload address that is returned is NOT the address of the
 *       block header. It is the address of the start of the 
 *       available memory for the requester.
 *
 * Tips: Be careful with pointer arithmetic and scale factors.
 */
void* alloc(int size) {     
	if (size < 1) return NULL;
	if (heap_start == NULL) return NULL;
	if (size > alloc_size - (int)sizeof(blockHeader)) return NULL;
	//All three conditions above are invalid, the third is the case where the 
	//Request is LARGER than the heap, big no no.
	
	int reqSize = size + sizeof(blockHeader);
	while (reqSize % 8 != 0) {//reqSize will be padded up to a multiple of 8
		reqSize++;
	}
	blockHeader* current = heap_start;
	blockHeader* best = NULL;
	//TWO pointers, one for current position and one to store the best block
	//Available
	int bestSize = 0;

	while (current->size_status != 1) {//walk up the heap and find the best fit
		int blockSize = current->size_status & ~3; //Mask to get size
	    int allocated = current->size_status & A_BIT;	

		if (!allocated && blockSize >= reqSize) {//A potential candidate
			if (best == NULL || blockSize < bestSize) {//Conditions to update
				best = current;
				bestSize = blockSize;		
			}	
			if (blockSize == reqSize) {//Same size, no improvement to be had		
				break;
			}	
		}
		current = (blockHeader*)((char *)current + blockSize); //Cast to char so 
															//that we move 
															//block_size bytes	
															// to next blockheader
	}
	if (best == NULL) {
		return NULL;	
	}

	int previous_P_bit = best->size_status & P_BIT;
	int remaining = bestSize - reqSize;

	if (remaining >= 8) {//SPLIT if remainder can hold free header plus footer
		best->size_status = reqSize | previous_P_bit | 1; //Take best, and store
//into it {reqSize, P_bit (state), and 1 because block is now allocated

		blockHeader* rest = (blockHeader *)((char *)best + reqSize);
		rest->size_status = remaining | P_BIT;

		blockHeader* footer = (blockHeader *)(
			(char *)rest + remaining - sizeof(blockHeader));

		footer->size_status = remaining;

        blockHeader* next =
            (blockHeader *)((char *)rest + remaining);

        if (next->size_status != 1) {
            next->size_status &= ~2;
        }	 
	} else { //Use the whole block
        best->size_status = bestSize | previous_P_bit | 1;

        blockHeader *next =
            (blockHeader *)((char *)best + bestSize);

        if (next->size_status != 1) {
            next->size_status |= 2;
        }
	}
	return (char *)best + sizeof(blockHeader); //Cast best to char* so we walk
											   // IN BYTES when adding the
											   // blockHeader offset (4bytes)
} 

/* 
 * Function for freeing up a previously allocated block.
 * Argument ptr: address of the block to be freed up.
 * Returns 0 on success.
 * Returns -1 on failure.
 * This function should:
 * - Return -1 if ptr is NULL.
 * - Return -1 if ptr is not a multiple of 8.
 * - Return -1 if ptr is outside of the heap space.
 * - Return -1 if ptr block is already freed.
 * - Update header(s) and footer as needed.
 *
 * If free results in two or more adjacent free blocks,
 * they will be immediately coalesced into one larger free block.
 * so free blocks require a footer (blockHeader works) to store the size
 *
 * TIP: work on getting immediate coalescing to work after your code 
 *      can pass the tests in partA and partB of tests/ directory.
 *      Submit code that passes partA and partB to Canvas before continuing.
 */                    
int free_block(void *ptr) {    
	if (heap_start == NULL || ptr == NULL) {
		return -1;	//Invalid conditions
	}
	if ((uintptr_t) ptr % 8 != 0) {
		return -1; //Invalid conditions
	}
	blockHeader* block = heap_start; // Start at the start of the heap
	
	while (block->size_status != A_BIT) { // Walk the heap (1 is the End mark)
		if ((void *)((char *)block + sizeof(blockHeader)) == ptr) {
			break; // Walk until we find a block whose payload starts @ ptr
		} // if

	int block_size = block->size_status & ~3;
	block = (blockHeader *)((char*)block + block_size);
	} // while

	if (block->size_status == 1 || (block->size_status & 1) == 0) {
		return -1; // If we walk the heap and theres no matching block,
				   // or it is already free, return -1
	} 
	
	int Size = block->size_status & ~3;
	int previous_P_BIT = block->size_status & P_BIT;
	
	// MERGE block with the next block iff. it is free:

	blockHeader* next_block = (blockHeader*)((char *)block + Size);
	
	if (next_block->size_status != 1 && (next_block->size_status & 1) == 0) {
		Size += next_block->size_status & ~3;
	}

	// MERGE block with previous block iff. it is free:

	if (!previous_P_BIT) {
		blockHeader* previous_footer = // the previous free block footer is 
									   // right before our header: 
			(blockHeader *)((char*)block - sizeof(blockHeader));

		int previous_size = previous_footer->size_status;
		block = (blockHeader *)((char *)block - previous_size);
		Size += previous_size;
		previous_P_BIT = block->size_status & P_BIT;
	}

	// Write the combined free block:
	block->size_status = Size | previous_P_BIT;
	
	blockHeader* footer = (blockHeader *)((char *)block + Size
						   - sizeof(blockHeader));
	footer->size_status = Size;
	
	// Update the following block that its predecessor is free
	next_block = (blockHeader *)((char *)block + Size);
	
	if (next_block->size_status != 1) {
		next_block->size_status &= ~2;
	}
	return 0; // return 0 indicating the operations went through
} 


/* 
 * Initializes the memory allocator.
 * Called ONLY once by a program.
 * Argument sizeOfRegion: the size of the heap space to be allocated.
 * Returns 0 on success.
 * Returns -1 on failure.
 */                    
int init_heap(int sizeOfRegion) {    

    static int allocated_once = 0; //prevent multiple myInit calls

    int   pagesize; // page size
    int   padsize;  // size of padding when heap size is not a multiple of page size
    void* mmap_ptr; // pointer to memory mapped area
    int   fd;

    blockHeader* end_mark;

    if (0 != allocated_once) {
        fprintf(stderr, 
                "Error:mem.c: InitHeap has allocated space during a previous call\n");
        return -1;
    }

    if (sizeOfRegion <= 0) {
        fprintf(stderr, "Error:mem.c: Requested block size is not positive\n");
        return -1;
    }

    // Get the pagesize from O.S. 
    pagesize = getpagesize();

    // Calculate padsize, as padding is required to round up sizeOfRegion 
    // to a multiple of pagesize
    padsize = sizeOfRegion % pagesize;
    padsize = (pagesize - padsize) % pagesize;

    alloc_size = sizeOfRegion + padsize;

    // Using mmap to allocate memory
    fd = open("/dev/zero", O_RDWR);
    if (-1 == fd) {
        fprintf(stderr, "Error:mem.c: Cannot open /dev/zero\n");
        return -1;
    }
    mmap_ptr = mmap(NULL, alloc_size, PROT_READ | PROT_WRITE, MAP_PRIVATE, fd, 0);
    if (MAP_FAILED == mmap_ptr) {
        fprintf(stderr, "Error:mem.c: mmap cannot allocate space\n");
        allocated_once = 0;
        return -1;
    }

    allocated_once = 1;

    // for double word alignment and end mark
    alloc_size -= 8;

    // Initially there is only one big free block in the heap.
    // Skip first 4 bytes for double word alignment requirement.
    heap_start = (blockHeader*) mmap_ptr + 1;

    // Set the end mark
    end_mark = (blockHeader*)((void*)heap_start + alloc_size);
    end_mark->size_status = 1;

    // Set size in header
    heap_start->size_status = alloc_size;

    // Set p-bit as allocated in header
    // Note a-bit left at 0 for free
    heap_start->size_status += 2;

    // Set the footer
    blockHeader *footer = (blockHeader*) ((void*)heap_start + alloc_size - 4);
    footer->size_status = alloc_size;

    return 0;
} 

/* STUDENTS MAY EDIT THIS FUNCTION, but do not change function header.
 * TIP: Review this implementation to see one way to traverse through
 *      the blocks in the heap.
 *
 * Can be used for DEBUGGING to help you visualize your heap structure.
 * It traverses heap blocks and prints info about each block found.
 * 
 * Prints out a list of all the blocks including this information:
 * No.      : serial number of the block 
 * Status   : free/used (allocated)
 * Prev     : status of previous block free/used (allocated)
 * t_Begin  : address of the first byte in the block (where the header starts) 
 * t_End    : address of the last byte in the block 
 * t_Size   : size of the block as stored in the block header
 */                     
void disp_heap() {     

    int    counter;
    char   status[6];
    char   p_status[6];
    char * t_begin = NULL;
    char * t_end   = NULL;
    int    t_size;

    blockHeader *current = heap_start;
    counter = 1;

    int used_size =  0;
    int free_size =  0;
    int is_used   = -1;

    fprintf(stdout, 
            "********************************** HEAP: Block List ****************************\n");
    fprintf(stdout, "No.\tStatus\tPrev\tt_Begin\t\tt_End\t\tt_Size\n");
    fprintf(stdout, 
            "--------------------------------------------------------------------------------\n");

    while (current->size_status != 1) {
        t_begin = (char*)current;
        t_size = current->size_status;

        if (t_size & 1) {
            // LSB = 1 => used block
            strcpy(status, "alloc");
            is_used = 1;
            t_size = t_size - 1;
        } else {
            strcpy(status, "FREE ");
            is_used = 0;
        }

        if (t_size & 2) {
            strcpy(p_status, "alloc");
            t_size = t_size - 2;
        } else {
            strcpy(p_status, "FREE ");
        }

        if (is_used) 
            used_size += t_size;
        else 
            free_size += t_size;

        t_end = t_begin + t_size - 1;

        fprintf(stdout, "%d\t%s\t%s\t0x%08lx\t0x%08lx\t%4i\n", counter, status, 
                p_status, (unsigned long int)t_begin, (unsigned long int)t_end, t_size);

        current = (blockHeader*)((char*)current + t_size);
        counter = counter + 1;
    }

    fprintf(stdout, 
            "--------------------------------------------------------------------------------\n");
    fprintf(stdout, 
            "********************************************************************************\n");
    fprintf(stdout, "Total used size = %4d\n", used_size);
    fprintf(stdout, "Total free size = %4d\n", free_size);
    fprintf(stdout, "Total size      = %4d\n", used_size + free_size);
    fprintf(stdout, 
            "********************************************************************************\n");
    fflush(stdout);

    return;  
} 

//		p3Heap.c		END OF FILE			202609
                                       
