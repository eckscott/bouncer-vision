# Camera

## Experience Summary

### How many hours did it take to complete assignment?
1.5

### What did you enjoy about this lab?
I loved this lab! It required a sense of creativity and had me recall past knowledge, to really solidify it

### What were the major challenges you had with this lab? Try to be as detailed as possible.
i still don't understand malloc super well? I think I understand the concept but it's still difficult to use things that aren't explain super clear, just written for us

## Lab Specific Tasks

### Creating Large Buffers

1. What command is used to allocate memory?

malloc

2. What library needs to be included in order to use this command?

stdlib.h

3. Where on the computer is the memory allocated? (Stack or Heap). Why is it stored there and not in the other place?

Heap, because there is a lot more space there for larger variables

4. What command is used to deallocate memory from the program? Why is it important to use this function?

free() it's important to use this so you can keep having open space on the heap when you're doing using that space

5. Look at the **Memory Allocation in C** link in the **Explore More!** section at the bottom of the lab. List the other memory allocation functions discussed in the article and what they do differently than the commands described above.

calloc() is just like malloc but initializes each block with 0 and has two parameters
realloc() is used to dynamically reallocate space if calloc() or malloc() did not allocate enough space

### Writing to a File

6. What do you need to do a file before you can write to it in C? What function is used for this?

You need to open it using fopen()

7. What function writes to a file in C?

fwrite()

8. What file mode allows for adding text to the end of the file?

"w"

9. What mode indicates that you are writing to a binary file?

"wb" or just b to indicate binary
