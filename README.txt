Names/RUID:
- Jason Nguyen/ jtn65
- Franco Silva/ fms61
--------------------------------------------------------------------------------
Test Plan:
    There are a few properties from our library that we need to have before it's considered correct. Starting with the error messages, "mymalloc.c" should be able to detect common usage errors concerning the malloc and free. Since the malloc and free given to us from the standard library can't report any specific errors, our implementations of mymalloc and myfree should be able to detect common usage errors. Some of the errors includes attempting to allocate bytes less or equal to 0, if the memory array reached maximum capacity and can't allocate more, or if the void pointer that is currently being requested to be freed doesn't exist or already been freed.
    Our implementations of mymalloc and myfree should also be able to successfully allocate the requested byte size and/or free the requested pointer. This includes the program able to coalesce two chunks into one, which is needed to allocate the memory requested, allocating bytes without overlapping with each other, and perform quickly than expected.

    To test to see if our properties are working, we intend to make a C file representing our "Testing.c" file to see if we managed to not only receive the common error messages, but if there are any errors with our implementations of mymalloc and myfree. Furthermore, we also intend to further see the robustness of our code using memgrind.c with its additional two stress cases. This will test if our code is able to execute quickly and can handle more than one-byte chunk and if it can coalesce chunks multiple times.

    Testing.C
        Our tests are called from the main function to see if it can pass all the tests at once:
            - Test1():
                Tests if our malloc design is able to allocate unallocated memory and return a void pointer, starting with 100 bytes. If it only returns NULL, then there is a problem with our mymalloc design. Otherwise, it would print "test1 passed."
            - Test2(): 
                Tests if our two pointers overlap with each other. If it does, then there is a problem with our code managing the metadata. Otherwise it would print out "test2 passed."
            -Test3():
                Tests that our allocated pointers do not overlap after being filled with distinct byte type patterns. This involves using a void*object array, a char pattern array, and a set size of 100 to allocate. Like test1(), if it returns a NULL, then it's considered an error. Otherwise, the test will go further in, using memset to fill in 100 bytes for a specific index in the object array while filling the pattern array with the same values. If our (char)object array pointer and pattern array does match the pattern we expected, then there's an error in our code such that our allocated pointers overlapped. Otherwise, we free every pointer in the array and cosider this another test passed. 
        The rest are detecting common usage errors similar to err.c, including testing if our mymalloc can detect a byte size allocation lower than 0.

    memgrind.C
        This performance test not only includes the first three required stress cases, but the last additional two that we've come up with to test the robustness of our malloc code. This includes using the mymalloc.h and <sys/time.h> and <time.h>. Once again, our tasks are called from main function to see if it can run all at once.
            -Task4():
                This test allocates the number of bytes based on the index number or current position of j all the way up to 4098. They are then immediately freed afterwards. This test will run until it has been tested 50 times outside of the nested loop. 
            -Task5():
                This test is similar to task3(), which requires us to randomly choose between allocation or deallocation and freeing the pointers if the allocations are more than the deallocations. However, instead of freeing the pointers from the top, we are freeing a random index from a pointer array between the number of allocations we have done and the starting index. We then replace the deallocated spot to the last chunk to avoid any unnecessary errors. This stress case will test how fast the code can run and coalescing the free spaces simultaneously. 


--------------------------------------------------------------------------------
What We Managed To Prove with our Design:
    We proved from memgrind.c that our code ran into problems not found from our Testing.c. We encountered a segmentation fault that was caused due to a mismanagement of metadata. As we tested further, we discovered that we've been adding more metadata instead of utilizing actual free spaces from our memory, leading to malloc not detecting any free memory due to freeing and adjacent coalescing despite having available memory than what our malloc managed to detect. To fix this segmentation error, we decided to just merge the blocks after it was free and merge blocks before freeing the requested pointer. 
    
--------------------------------------------------------------------------------
Additional Notes to Point Out:
- No additional notes worth pointing out.

