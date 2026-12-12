import time
import numpy as np

# https://adventofcode.com/2015/day/13

#---------------------------
start = time.time()
#---------------------------

ans = 0

file = open("input.txt", "r")

for line in file:
    line = line.strip()
    a = list(line.split(' '))


print(ans)

#---------------------------
end = time.time()
print("Duration: {}ms".format(int((end - start) * 1000)))
#---------------------------