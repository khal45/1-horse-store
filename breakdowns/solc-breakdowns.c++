// 0x6080604052  34801561000f575f80fd5b506101438061001d5f395ff3fe608060405234801561000f575f80fd5b5060043610610034575f3560e01c8063cdfead2e14610038578063e026c01714610054575b5f80fd5b610052600480360381019061004d91906100ba565b610072565b005b61005c61007b565b60405161006991906100f4565b60405180910390f35b805f8190555050565b5f8054905090565b5f80fd5b5f819050919050565b61009981610087565b81146100a3575f80fd5b50565b5f813590506100b481610090565b92915050565b5f602082840312156100cf576100ce610083565b5b5f6100dc848285016100a6565b91505092915050565b6100ee81610087565b82525050565b5f6020820190506101075f8301846100e5565b9291505056fea264697066735822122034d1d927ef97d7c45fbf5937b48a42c74fc172a2114b1732e826129f388238b564736f6c63430008140033 

// 3 sections:
// 1. Contract Creation Code
// 2. Runtime
// 3. Metadata

// 1. Contract Creation Code
PUSH1 0x80  // [0x80]
PUSH1 0x40  // [0x40, 0x80]
MSTORE      // []       // Memory 0x40 -> 0x80

// What's this chunk do
// If someone sent value with this call revert!
// Otherwise, jump, to continue execution
CALLVALUE           // [msg.value]
DUP1                // [msg.value, msg.value]
ISZERO              // [msg.value == 0, msg.value]
PUSH2 0x000f        // [0x000f, msg.value == 0, msg.value]
JUMPI               // [msg.value]
PUSH0               // [0x00, msg.value]
DUP1                // [0x00, 0x00, msg.value]
REVERT              // [msg.value]

// Jump dest if msg.value == 0
// Sticks the runtime code on chain
JUMPDEST            // [msg.value]
POP                 // []
PUSH2 0x0143        // [0x0143]
DUP1                // [0x0143, 0x0143]
PUSH2 0x001d        // [0x001d, 0x0143, 0x0143]
PUSH0               // [0x00, 0x001d, 0x0143, 0x0143]
CODECOPY            // [0x0143]         Memory:[runtime code] 
PUSH0               // [0x00, 0x0143]
RETURN              // []
INVALID             // []

// 2. Runtime Code
// Entry point of all calls
// free memory pointer
PUSH1 0x80
PUSH1 0x40
MSTORE

// Checking for msg.value, and if given, reverting 
CALLVALUE   // [msg.value]
DUP1        // [msg.value msg.value]
ISZERO      // [msg.value == 0, msg.value]
PUSH2 0x000f // [0x000f, msg.value == 0, msg.value]
JUMPI        // [msg.value]
// Jump to "continue!" if msg.value == 0

PUSH0        // [0x00, msg.value]
DUP1         // [0x00, 0x00, msg.value]
REVERT       // [msg.value]

// If msg.value == 0, start here!
// continue!
// This is checking to see if there is enough calldata for a function selector!
JUMPDEST            // [msg.value]
POP                 // [0]
PUSH1 0x04          // [0x04]
CALLDATASIZE        // [calldata_size, 0x04]
LT                  // [calldata_size < 0x04] 
PUSH2 0x0034        // [0x0034, calldata_size < 0x04]
JUMPI               // []
// if calldata_size < 0x040 -> calldata_jump

// Function dispatching in solidity
PUSH0               // [0]
CALLDATALOAD        // [32bytes of calldata]
PUSH1 0xe0          // [0xe0, 32 bytes of calldata]
SHR                 // [calldata[0:4]]  // function_selector

// Function dispatching for update_number_of_horses
DUP1                // [func_selector, func_selector]
PUSH4 0xcdfead2e    // [0xcdfead2e, func_selector, func_selector]
EQ                  // [func_selector == 0xcdfead2e, func_selector]
PUSH2 0x0038        // [0x34, func_selector == 0xcdfead2e, func_selector]
JUMPI               // func_selector
// if func_selector == 0xcdfead2e -> update_number_of_horses

// Function dispatching for read_number_of_horses
DUP1                // [func_selector, func_selector]
PUSH4 0xe026c017    // [0xe026c017, func_selector, func_selector]
EQ                  // [func_selector == 0xe026c017, func_selector]
PUSH2 0x0054        // [0x45, func_selector == 0xe026c017, func_selector]
JUMPI               // [func_selector]
// if func_selector == 0xe026c017 -> read_number_of_horses

// calldata_jump
// Revert Jumpdest
JUMPDEST        // []
PUSH0           // [0]
DUP1            // [0, 0]
REVERT          // [0]

// 
JUMPDEST            // [func_selector]
PUSH2 0x0052        // [0x0052, func_selector]
PUSH1 0x04          // [0x04, 0x0052, func_selector]
DUP1                // [0x04, 0x04, 0x0052, func_selector]
CALLDATASIZE        // [calldata_size, 0x04, 0x04, 0x0052, func_selector]
SUB                 // [calldata_size - 0x04, 0x04, 0x0052, func_selector]
DUP2                // [0x04, calldata_size - 0x04, 0x04, 0x0052, func_selector]
ADD                 // 
SWAP1
PUSH2 0x004d
SWAP2
SWAP1
PUSH2 0x00ba
JUMP
JUMPDEST
PUSH2 0x0072
JUMP
JUMPDEST
STOP
JUMPDEST
PUSH2 0x005c
PUSH2 0x007b
JUMP
JUMPDEST
PUSH1 0x40
MLOAD
PUSH2 0x0069
SWAP2
SWAP1
PUSH2 0x00f4
JUMP
JUMPDEST
PUSH1 0x40
MLOAD
DUP1
SWAP2
SUB
SWAP1
RETURN
JUMPDEST
DUP1
PUSH0
DUP2
SWAP1
SSTORE
POP
POP
JUMP
JUMPDEST
PUSH0
DUP1
SLOAD
SWAP1
POP
SWAP1
JUMP
JUMPDEST
PUSH0
DUP1
REVERT
JUMPDEST
PUSH0
DUP2
SWAP1
POP
SWAP2
SWAP1
POP
JUMP
JUMPDEST
PUSH2 0x0099
DUP2
PUSH2 0x0087
JUMP
JUMPDEST
DUP2
EQ
PUSH2 0x00a3
JUMPI
PUSH0
DUP1
REVERT
JUMPDEST
POP
JUMP
JUMPDEST
PUSH0
DUP2
CALLDATALOAD
SWAP1
POP
PUSH2 0x00b4
DUP2
PUSH2 0x0090
JUMP
JUMPDEST
SWAP3
SWAP2
POP
POP
JUMP
JUMPDEST
PUSH0
PUSH1 0x20
DUP3
DUP5
SUB
SLT
ISZERO
PUSH2 0x00cf
JUMPI
PUSH2 0x00ce
PUSH2 0x0083
JUMP
JUMPDEST
JUMPDEST
PUSH0
PUSH2 0x00dc
DUP5
DUP3
DUP6
ADD
PUSH2 0x00a6
JUMP
JUMPDEST
SWAP2
POP
POP
SWAP3
SWAP2
POP
POP
JUMP
JUMPDEST
PUSH2 0x00ee
DUP2
PUSH2 0x0087
JUMP
JUMPDEST
DUP3
MSTORE
POP
POP
JUMP
JUMPDEST
PUSH0
PUSH1 0x20
DUP3
ADD
SWAP1
POP
PUSH2 0x0107
PUSH0
DUP4
ADD
DUP5
PUSH2 0x00e5
JUMP
JUMPDEST
SWAP3
SWAP2
POP
POP
JUMP
INVALID
LOG2
PUSH5 0x6970667358
INVALID
SLT
KECCAK256
CALLVALUE
INVALID
INVALID
INVALID
INVALID
SWAP8
INVALID
INVALID
PUSH0
INVALID
MSIZE
CALLDATACOPY
INVALID
DUP11
TIMESTAMP
INVALID
INVALID
INVALID
PUSH19 0xa2114b1732e826129f388238b564736f6c6343
STOP
ADDMOD
EQ
STOP
CALLER