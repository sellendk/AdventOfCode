import time
import numpy as np
import hashlib

# https://adventofcode.com/2015/day/4

#---------------------------
start = time.time()
#---------------------------

ans = 0

file = "iwrupvqb"

i = 0
while True:
    res = hashlib.md5((file + str(i)).encode()).hexdigest()
    if res.startswith("000000"):
        print(i)
        break

    i += 1


print(ans)

#---------------------------
end = time.time()
print("Duration: {}ms".format(int((end - start) * 1000)))
#---------------------------