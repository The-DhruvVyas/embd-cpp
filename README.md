This repo is about embedded c concept and filter question that are focused on embedded system. 


Some important question list.
[] bitvise operator - and(&), or(|), xor(^), not(~), left_shift(<<), right_shift(>>)
    bit masking
    shift, toggle, check 
    set_bit, 
    clear_bit, 
    toggle_bit,
    numbers of 1s bit, 
    reverse a bit,
    single number.

[] string manupulation.
    reverse string,
    Validate a palindrome,
    string to interger conversion (atoi)

[] Array - memory traversal, sliding windows, raw data buffer.
    two sum, 
    moving zeroes, 
    design circular queue.

[] pointers, function pointers, callback function
    Function Pointers
    q1. diff b/w (*func_ptr)(); and *func_ptr ();
    (*func_ptr)(); - implementation of function pointer.
    *func_ptr (); - this is a normal function implementation which is  return a pointer.
     
[] Linklist
    reverse Linklist, linklist cycle.

[] Typecast : 
implicite and explicite

[] keywords volatile, static, const
[] structure padding, data alignment , using union for bitfields.
[] intrupt service routines, race condition, mutex vs semaphore.
[] circular buffer/ ring buffer 
[] state machine FSM 
[] memcpy() memset()


# Build 
For comiling code

gcc -o output_filename my_program 
./output_filename 

## WebSocket demo

See [websocket/README.md](websocket/README.md) for a C WebSocket echo server
and browser client that send and receive text messages.

```sh
make -C websocket run
```

Then open http://127.0.0.1:8080 in your browser.
