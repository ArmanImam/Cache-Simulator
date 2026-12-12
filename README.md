# Cache-Simulator

Simulator Input
```
./SIM <CACHE_SIZE> <ASSOC> <REPLACEMENT> <WB> <TRACE_FILE>
```
  1) CACHE_SIZE = The size of the simulated cache in bytes 
  2) ASSOC = The associativity 
  3) REPLACEMENT = Replacement policy: 0 means LRU, 1 means FIFO 
  4) WB = Write-back policy: 0 means write-through, 1 means write-back 
  5) TRACE_FILE = trace file name with full path

Simulator Output:
```
<Total Miss Ratio> <# of Writes to memory> <# of Reads to memory>
```

Main File:
cache.c

Trace Files:
MiniFE.txt
XSBench.txt
