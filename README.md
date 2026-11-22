# Page-Fault Analysis Project COP4634
### By Jackson Puls and Ayden Petersen

A program that runs an experiment to test the effects of page faults on different memory operations. The experiment uses a very large 2D matrix consisting of roughly 80MB of data in rows that are the exact length of a page. The different memory operations tested are read row wise, read column wise, write row wise, write column wise. The operation is performed on every element of matrix 10 times with the runtime of each iteration recorded. At the end a table will be printed showing the runtimes as well as the average runtime for comparison. This table can be uploaded and graphed in excel.


## Build
```
make clean
make
```

## Run
Print to terminal:
```
./pagefault
```

Print to csv:
```
./pagefault < file.csv
```

## Notes
