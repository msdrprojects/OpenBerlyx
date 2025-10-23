/* OpenBerlyx Secure Filesystem
 * Tiny secure filesystem with encryption and integrity protection
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>

// SecureFS constants
#define SECUREFS_MAGIC 0x53454355  // "SECU"
#define SECUREFS_VERSION 1
#define SECUREFS_BLOCK_SIZE 4096
#define SECUREFS_MAX_FILENAME 255
#define SECUREFS_MAX_PATH 1024
#define SECUREFS_KEY_SIZE 32
#define SECUREFS_IV_SIZE 16
#define SECUREFS_HASH_SIZE 32

// Encryption algorithms
#define SECUREFS_CIPHER_AES256 1
#define SECUREFS_CIPHER_CHACHA20 2

// Hash algorithms
#define SECUREFS_HASH_SHA256 1
#define SECUREFS_HASH_BLAKE3 2

// SecureFS structures
typedef struct {
    uint32_t magic;
    uint32_t version;
    uint32_t block_size;
    uint64_t total_blocks;
    uint64_t free_blocks;
    uint32_t cipher_algorithm;
    uint32_t hash_algorithm;
    uint8_t master_key[SECUREFS_KEY_SIZE];
    uint8_t root_hash[SECUREFS_HASH_SIZE];
    uint64_t last_mount;
    uint64_t last_write;
    uint32_t checksum;
} securefs_superblock_t;

typedef struct {
    uint32_t inode_num;
    uint32_t type;
    uint32_t mode;
    uint32_t uid;
    uint32_t gid;
    uint64_t size;
    uint64_t encrypted_size;
    uint64_t atime;
    uint64_t mtime;
    uint64_t ctime;
    uint8_t encryption_key[SECUREFS_KEY_SIZE];
    uint8_t iv[SECUREFS_IV_SIZE];
    uint8_t hash[SECUREFS_HASH_SIZE];
    uint32_t direct_blocks[12];
    uint32_t indirect_block;
    uint32_t double_indirect;
} securefs_inode_t;

typedef struct {
    uint32_t inode_num;
    uint16_t name_len;
    uint8_t name_hash[SECUREFS_HASH_SIZE];
    char name[SECUREFS_MAX_FILENAME];
} securefs_dirent_t;

// SecureFS state
static securefs_superblock_t* fs_superblock = NULL;
static uint8_t* block_bitmap = NULL;
static uint8_t* inode_bitmap = NULL;
static securefs_inode_t* inode_table = NULL;
static bool fs_mounted = false;
static uint8_t master_key[SECUREFS_KEY_SIZE];

// Forward declarations
bool securefs_mount(const char* device);
void securefs_unmount(void);
bool securefs_create_file(const char* path, uint32_t mode);
bool securefs_create_directory(const char* path, uint32_t mode);
bool securefs_remove(const char* path);
bool securefs_read_file(const char* path, void* buffer, size_t size, size_t offset);
bool securefs_write_file(const char* path, const void* data, size_t size, size_t offset);
bool securefs_encrypt_block(const void* plaintext, void* ciphertext, size_t size, const uint8_t* key, const uint8_t* iv);
bool securefs_decrypt_block(const void* ciphertext, void* plaintext, size_t size, const uint8_t* key, const uint8_t* iv);
bool securefs_hash_data(const void* data, size_t size, uint8_t* hash);
bool securefs_verify_hash(const void* data, size_t size, const uint8_t* expected_hash);
uint32_t securefs_allocate_block(void);
void securefs_free_block(uint32_t block);
uint32_t securefs_allocate_inode(void);
void securefs_free_inode(uint32_t inode_num);
bool securefs_read_block(uint32_t block_num, void* buffer);
bool securefs_write_block(uint32_t block_num, const void* data);

// Mount secure filesystem
bool securefs_mount(const char* device) {
    if (fs_mounted) {
        return true;
    }
    
    // Allocate memory for filesystem structures
    fs_superblock = (securefs_superblock_t*)malloc(sizeof(securefs_superblock_t));
    if (!fs_superblock) {
        return false;
    }
    
    // Initialize superblock
    fs_superblock->magic = SECUREFS_MAGIC;
    fs_superblock->version = SECUREFS_VERSION;
    fs_superblock->block_size = SECUREFS_BLOCK_SIZE;
    fs_superblock->total_blocks = 1024;  // 4MB filesystem
    fs_superblock->free_blocks = 1024;
    fs_superblock->cipher_algorithm = SECUREFS_CIPHER_AES256;
    fs_superblock->hash_algorithm = SECUREFS_HASH_SHA256;
    
    // Generate master key (in real implementation, this would be derived from user password)
    for (int i = 0; i < SECUREFS_KEY_SIZE; i++) {
        master_key[i] = i;  // Simplified key generation
    }
    memcpy(fs_superblock->master_key, master_key, SECUREFS_KEY_SIZE);
    
    // Allocate bitmaps
    block_bitmap = (uint8_t*)malloc(fs_superblock->total_blocks / 8);
    inode_bitmap = (uint8_t*)malloc(256 / 8);  // 256 inodes
    
    if (!block_bitmap || !inode_bitmap) {
        securefs_unmount();
        return false;
    }
    
    // Initialize bitmaps
    memset(block_bitmap, 0, fs_superblock->total_blocks / 8);
    memset(inode_bitmap, 0, 256 / 8);
    
    // Allocate inode table
    inode_table = (securefs_inode_t*)malloc(256 * sizeof(securefs_inode_t));
    if (!inode_table) {
        securefs_unmount();
        return false;
    }
    
    // Initialize inode table
    memset(inode_table, 0, 256 * sizeof(securefs_inode_t));
    
    // Create root directory
    securefs_inode_t* root = &inode_table[0];
    root->inode_num = 1;
    root->type = 2;  // Directory
    root->mode = 0755;
    root->size = 0;
    root->encrypted_size = 0;
    
    // Generate encryption key for root directory
    for (int i = 0; i < SECUREFS_KEY_SIZE; i++) {
        root->encryption_key[i] = i + 1;
    }
    
    // Generate IV for root directory
    for (int i = 0; i < SECUREFS_IV_SIZE; i++) {
        root->iv[i] = i + 1;
    }
    
    // Mark root inode as used
    inode_bitmap[0] |= 0x01;
    
    fs_mounted = true;
    return true;
}

// Unmount secure filesystem
void securefs_unmount(void) {
    if (!fs_mounted) {
        return;
    }
    
    if (fs_superblock) {
        free(fs_superblock);
        fs_superblock = NULL;
    }
    
    if (block_bitmap) {
        free(block_bitmap);
        block_bitmap = NULL;
    }
    
    if (inode_bitmap) {
        free(inode_bitmap);
        inode_bitmap = NULL;
    }
    
    if (inode_table) {
        free(inode_table);
        inode_table = NULL;
    }
    
    fs_mounted = false;
}

// Create file with encryption
bool securefs_create_file(const char* path, uint32_t mode) {
    if (!fs_mounted) {
        return false;
    }
    
    // Allocate new inode
    uint32_t new_inode_num = securefs_allocate_inode();
    if (new_inode_num == 0) {
        return false;
    }
    
    // Initialize new inode
    securefs_inode_t* new_inode = &inode_table[new_inode_num - 1];
    new_inode->inode_num = new_inode_num;
    new_inode->type = 1;  // File
    new_inode->mode = mode;
    new_inode->size = 0;
    new_inode->encrypted_size = 0;
    
    // Generate encryption key for file
    for (int i = 0; i < SECUREFS_KEY_SIZE; i++) {
        new_inode->encryption_key[i] = (i + new_inode_num) & 0xFF;
    }
    
    // Generate IV for file
    for (int i = 0; i < SECUREFS_IV_SIZE; i++) {
        new_inode->iv[i] = (i + new_inode_num) & 0xFF;
    }
    
    return true;
}

// Encrypt block
bool securefs_encrypt_block(const void* plaintext, void* ciphertext, size_t size, const uint8_t* key, const uint8_t* iv) {
    // Simplified encryption (XOR with key)
    const uint8_t* pt = (const uint8_t*)plaintext;
    uint8_t* ct = (uint8_t*)ciphertext;
    
    for (size_t i = 0; i < size; i++) {
        ct[i] = pt[i] ^ key[i % SECUREFS_KEY_SIZE] ^ iv[i % SECUREFS_IV_SIZE];
    }
    
    return true;
}

// Decrypt block
bool securefs_decrypt_block(const void* ciphertext, void* plaintext, size_t size, const uint8_t* key, const uint8_t* iv) {
    // Simplified decryption (XOR with key)
    const uint8_t* ct = (const uint8_t*)ciphertext;
    uint8_t* pt = (uint8_t*)plaintext;
    
    for (size_t i = 0; i < size; i++) {
        pt[i] = ct[i] ^ key[i % SECUREFS_KEY_SIZE] ^ iv[i % SECUREFS_IV_SIZE];
    }
    
    return true;
}

// Hash data
bool securefs_hash_data(const void* data, size_t size, uint8_t* hash) {
    // Simplified hash (XOR all bytes)
    const uint8_t* d = (const uint8_t*)data;
    memset(hash, 0, SECUREFS_HASH_SIZE);
    
    for (size_t i = 0; i < size; i++) {
        hash[i % SECUREFS_HASH_SIZE] ^= d[i];
    }
    
    return true;
}

// Verify hash
bool securefs_verify_hash(const void* data, size_t size, const uint8_t* expected_hash) {
    uint8_t computed_hash[SECUREFS_HASH_SIZE];
    securefs_hash_data(data, size, computed_hash);
    return memcmp(computed_hash, expected_hash, SECUREFS_HASH_SIZE) == 0;
}

// Allocate block
uint32_t securefs_allocate_block(void) {
    if (!fs_mounted) {
        return 0;
    }
    
    for (uint32_t i = 0; i < fs_superblock->total_blocks; i++) {
        if (!(block_bitmap[i / 8] & (1 << (i % 8)))) {
            block_bitmap[i / 8] |= (1 << (i % 8));
            fs_superblock->free_blocks--;
            return i + 1;
        }
    }
    
    return 0;  // No free blocks
}

// Free block
void securefs_free_block(uint32_t block) {
    if (!fs_mounted || block == 0) {
        return;
    }
    
    uint32_t block_num = block - 1;
    if (block_num < fs_superblock->total_blocks) {
        block_bitmap[block_num / 8] &= ~(1 << (block_num % 8));
        fs_superblock->free_blocks++;
    }
}

// Allocate inode
uint32_t securefs_allocate_inode(void) {
    if (!fs_mounted) {
        return 0;
    }
    
    for (uint32_t i = 0; i < 256; i++) {
        if (!(inode_bitmap[i / 8] & (1 << (i % 8)))) {
            inode_bitmap[i / 8] |= (1 << (i % 8));
            return i + 1;
        }
    }
    
    return 0;  // No free inodes
}

// Free inode
void securefs_free_inode(uint32_t inode_num) {
    if (!fs_mounted || inode_num == 0) {
        return;
    }
    
    uint32_t inode_index = inode_num - 1;
    if (inode_index < 256) {
        inode_bitmap[inode_index / 8] &= ~(1 << (inode_index % 8));
        memset(&inode_table[inode_index], 0, sizeof(securefs_inode_t));
    }
}
