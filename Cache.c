//Name: Arman Imam

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

//INPUTS: ./SIM <CACHE_SIZE> <ASSOC> <REPLACEMENT> <WB>  <TRACE_FILE> 
//OUTPUTS: <Total Miss Ratio> <# of Writes to memory> <# of Reads to memory>


// Constants for the cache configuration

#define MAX_NUM_SETS 2048/* Configure number of sets */
#define MAX_ASSOC 64 /* Configure cache associativity */
#define BLOCK_SIZE 64 // 64 bytes as block size

//Inputs
int cache_size;
int assoc;
int replacement;  //LRU = 0, FIFO = 1
int wb;     

//NUM_SETS = CACHE_SIZE / (BLOCK_SIZE * ASSOC)
int num_sets;

// Define the arrays for the cache simulation
long long int tag_array[MAX_NUM_SETS][MAX_ASSOC];       //which block is here?
long long int lru_position[MAX_NUM_SETS][MAX_ASSOC];    //which block was used least recently?
bool dirty[MAX_NUM_SETS][MAX_ASSOC];                    //for writeback, does it need to be written back to memory when evicted? true = modified, false = not modified

// Variables to maintain the simulation statistics
int Hit = 0;
int Miss = 0;

bool valid[MAX_NUM_SETS][MAX_ASSOC] = {false}; //Checks if cache slot has block or is empty

long long int memory_writes = 0;
long long int memory_reads = 0;
long long int lru_counter = 0;

// Forward declarations
void Update_lru(unsigned long long int add);
void Update_fifo(unsigned long long int add);

// Function to simulate cache access
void Simulate_access(char op, unsigned long long int add) {
    int set = (add / BLOCK_SIZE) % num_sets;
    long long int tag = add / BLOCK_SIZE;
    int hit = 0;
    
    //Checks for HIT
    for (int i = 0; i < assoc; i++) {
        //HIT
        if (valid[set][i] && tag == tag_array[set][i]) {
            // Cache hit scenario
            Hit++;
            
            // Choose policy (LRU or FIFO) based on the configuration
            //LRU = 0, FIFO = 1
            //CHECK if LRU, mark this block as mostly recently changed
            if (replacement == 0) {
                Update_lru(add);
            } 
            //FIFO, leave insertion order unchanged
            else { 
                Update_fifo(add);
            }

            //Handle write operation
            if(op == 'W'){
                //Writethrough
                if(wb == 0){
                    memory_writes++;
                }
                //Writeback
                else{
                    dirty[set][i] = true;
                }
            }
            hit = 1;
            break;
        } 
        
    }
    //MISS
    if(hit == 0) {
        // Cache miss scenario
        Miss++;
        // Handle the miss scenario here
        //We need to add the current data into the cache
        
        //find empty way
        int way = -1;

        //If there's an empty way, place it there
        for(int j = 0; j < assoc; j++){
            if(!valid[set][j]){
                way = j;
                break;
            }
        }
        //IF there's no empty way, choose LRU/FIFO path
        if(way == -1){
            //Set is full
            way = 0;

            //Checks least recently used
            for (int j = 1; j < assoc; j++) {
                if (lru_position[set][j] < lru_position[set][way]){
                    way = j;
                }
            }

            //Write dirty back to memory
            if(wb == 1 && dirty[set][way]){
                memory_writes++;
            }
        }

        //Read the requested block from memory
        memory_reads++;

        //Place new block in the cache
        tag_array[set][way] = tag;
        valid[set][way] = true;
        dirty[set][way] = false;

        ++lru_counter;
        lru_position[set][way] = lru_counter;
        
        //if the operation is a write
        if(op == 'W'){
            //Write through
            if(wb == 0){
                memory_writes++;
            }
            //Write back
            else{
                dirty[set][way] = true;
            }
        }

    }
}

// Update functions for different policies
void Update_lru(unsigned long long int add) {
    // Logic for updating LRU policy
    int set = (add / BLOCK_SIZE) % num_sets;
    long long int tag = add / BLOCK_SIZE;

    for(int i = 0; i < assoc; i++){

        //check if cache present and has the tage
        if(valid[set][i] && tag_array[set][i] == tag){
            //Mark this block as most recently used
            lru_counter++;
            lru_position[set][i]= lru_counter;
            
            break;
        }
    }
}

void Update_fifo(unsigned long long int add) {
    // Logic for updating FIFO policy
   (void)add;
    //FIFO order doesn't change on cache hit.
}


int main(int argc, char *argv[]) {
    //./SIM <CACHE_SIZE> <ASSOC> <REPLACEMENT> <WB>  <TRACE_FILE>  
    //argv0     argv1     argv2      argv3    argv4   argv5
    //argc = 6

    //Check if all 5 arguments are given
    if(argc != 6)
        return 1;
    
    //INPUTS FROM COMMAND LINE
    cache_size = atoi(argv[1]);
    assoc = atoi(argv[2]);
    replacement = atoi(argv[3]);
    wb = atoi(argv[4]);


    //NUM_SETS = CACHE_SIZE / (BLOCK_SIZE * ASSOC)
    num_sets = cache_size / (BLOCK_SIZE * assoc);
    
    //Example: W 0x7fff6c5b7b80
    char op;           //W
    unsigned long long int add; //0x7fff6c5b7b80
    FILE *file = fopen(argv[5], "r");

    // Check if the file opened successfully
    if (!file) {
        printf("Error: Could not open the trace file.\n");
        return 1;
    }

    // Read until end of file
    while (!feof(file)) {
        // Read operation and address
        fscanf (file, "%c %llx", &op, &add ) ;
        
        //Begin the simulation for each address read
        Simulate_access(op, add);

        
    }

    // Print out the statistics
    double missRatio = (double) Miss/(Miss+Hit);
    printf("Miss Ratio: %.6f\n", missRatio);
    printf("write: %lld\n", memory_writes);
    printf("read: %lld\n", memory_reads);

    fclose(file);
    return 0;
}
