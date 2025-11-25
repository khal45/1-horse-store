// 0x6080604052 
// 348015600e575f80fd5b50600436106030575f3560e01c8063cdfead2e146034578063e026c017146045575b5f80fd5b6043603f3660046059565b5f55565b005b5f5460405190815260200160405180910390f35b5f602082840312156068575f80fd5b503591905056fea26469706673582212208ff85799228ed466c9e621e8129fed9d79c7c1f6b61a85b90a4949811e220f9d64736f6c63430008140033


// 3 sections:
// 1. Contract Creation Code
// 2. Runtime
// 3. Metadata

// 1. Contract Creation Code
PUSH1 0x80
PUSH1 0x40
MSTORE

// What's this chunk do
// If someone sent value with this call revert!
// Otherwise, jump, to continue execution
CALLVALUE           // [msg.value]
DUP1                // [msg.value msg.value]
ISZERO              // [msg.value == 0, msg.value]
PUSH1 0x0e          // [0x0e, msg.value == 0, msg.value]
JUMPI               // [msg.value]
PUSH0               // [0x00, msg.value]
DUP1                // [0x00, msg.value]
REVERT              // [msg.value]

// Jump dest if msg.value == 0
// Sticks the runtime code on chain
JUMPDEST            // [msg.value]
POP                 // []
PUSH1 0x04          // [0x04]
CALLDATASIZE        // [calldata_size, 0x04]
LT                  // [calldata_size < 0x04]
PUSH1 0x30          // [0x30, calldata_size < 0x04]
JUMPI               // []
// if calldata_size < 0x04 -> calldata_jump

PUSH0               // [0x00]
CALLDATALOAD        // [32bytes of calldata]
PUSH1 0xe0          // [0xe0, 32 bytes of calldata]
SHR                 // [calldata[0:4]]    // function_selector

// Function dispatching for update_number_of_horses
DUP1                // [func_selector, func_selector]
PUSH4 0xcdfead2e    // [0xcdfead2e, func_selector, func_selector]
EQ                  // [func_selector == 0xcdfead2e, func_selector]
PUSH1 0x34          // [0x34, func_selector == 0xcdfead2e, func_selector]
JUMPI               // [func_selector]
// if func_selector == 0xcdfead2e -> update_number_of_horses

// Function dispatching for read_number_of_horses
DUP1                // [func_selector, func_selector]
PUSH4 0xe026c017    // [0xe026c017, func_selector, func_selector]
EQ                  // [func_selector == 0xe026c017, func_selector]
PUSH1 0x45          // [0x45, func_selector == 0xe026c017, func_selector]
JUMPI               // [func_selector]
// if func_selector == 0xe026c017 -> read_number_of_horses 

// calldata_jump
// Revert Jumpdest
JUMPDEST          // []  
PUSH0             // [0]
DUP1              // [0, 0]
REVERT            // []

// update_number_of_horses jump dest 1
JUMPDEST          // [func_selector]
PUSH1 0x43        // [0x43, func_selector]
PUSH1 0x3f        // [0x3f, 0x43, func_selector]
CALLDATASIZE      // [calldata_size, 0x3f, 0x43, func_selector]
PUSH1 0x04        // [0x04, calldata_size, 0x3f, 0x43, func_selector]
PUSH1 0x59        // [0x59, 0x04, calldata_size, 0x3f, 0x43, func_selector]
JUMP              // [0x04, calldata_size, 0x3f, 0x43, func_selector]

// Jump dest 4
// We can finally run an sstore to save our value to storage
// 1. Function dispatch
// 2. Checked for msg.value
// 3. Checked that calldata is long enough
// 4. Received the number to use from the calldata

JUMPDEST     // [calldata (of numberToUpdate), 0x3f, 0x43, func_selector]
PUSH0        // [0, calldata (of numberToUpdate), 0x3f, 0x43, func_selector]
SSTORE       // [0x3f, 0x43, func_selector]
JUMP         // [0x43, func_selector]
JUMPDEST
STOP
JUMPDEST
PUSH0
SLOAD
PUSH1 0x40
MLOAD
SWAP1
DUP2
MSTORE
PUSH1 0x20
ADD
PUSH1 0x40
MLOAD
DUP1
SWAP2
SUB
SWAP1
RETURN

// update_number_of_horses jump dest 2
// Check to see if there is a value to update the horse number to
// The total calldata should be 4 bytes for the function selector and 32 bytes for horse number
JUMPDEST                    // [0x04, calldata_size, 0x3f, 0x43, func_selector]
PUSH0                       // [0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
PUSH1 0x20                  // [0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
DUP3                        // [0x04, 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
DUP5                        // [calldata_size, 0x04, 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
SUB                         // [calldata_size - 0x04, 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]

// is there more calldata than just the function selector?
// function selector + data (bytes32)
SLT                         // [calldata_size - 0x04 < 0x20, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
ISZERO                      // [calldata_size - 0x04 < 0x20 == 0, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
PUSH1 0x68                  // [0x68, calldata_size - 0x04 < 0x20 == 0, 0x00, 0x04, calldata_size, 0x3f, 0x43, func_selector]
JUMPI                       // [0, 0x04, calldata_size, 0x3f, 0x43, func_selector]
// We are going to jump to jump dest 3 if there is more calldata than function selector + 0x20

// Revert if there isn't enough calldata!
PUSH0                       // [0, 0, 0x04, calldata_size, 0x3f, 0x43, func_selector]
DUP1                        // [0, 0, 0, 0x04, calldata_size, 0x3f, 0x43, func_selector]
REVERT                      // [0, 0x04, calldata_size, 0x3f, 0x43, func_selector]

// update_horse_number jump dest 3 
// Grab the calldata for updating the horse number and then delete some stuff in the stack 
JUMPDEST                    // [0, 0x04, calldata_size, 0x3f, 0x43, func_selector]
POP                         // [0x04, calldata_size, 0x3f, 0x43, func_selector]
CALLDATALOAD                // [calldata (of numberToUpdate), calldata_size, 0x3f, 0x43, func_selector]
SWAP2                       // [0x3f, calldata_size, calldata (of numberToUpdate), 0x43, func_selector]
SWAP1                       // [calldata_size, 0x3f, calldata (of numberToUpdate), 0x43, func_selector]
POP                         // [0x3f, calldata (of numberToUpdate), 0x43, func_selector]
JUMP                        // [calldata (of numberToUpdate), 0x43, func_selector]
// jump to jump dest 4 

INVALID
LOG2
PUSH5 0x6970667358
INVALID
SLT
KECCAK256
DUP16
INVALID
JUMPI
SWAP10
INVALID
DUP15
INVALID
PUSH7 0xc9e621e8129fed
SWAP14
PUSH26 0xc7c1f6b61a85b90a4949811e220f9d64736f6c63430008140033