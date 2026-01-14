import random
import time
import numpy as np
import sympy
import scipy.optimize

# https://adventofcode.com/2025/day/10

#---------------------------
start = time.time()
#---------------------------

ans = 0

file = open("input.txt", "r")

for line in file:
    line = line.strip()
    a = list(line.split(' '))

    buttons = 0
    sz = 0
    
    for it in a:
        l = len(it)

        if it[0] == '(':
            buttons += 1

        if it[0] == '{':
            b = list()

            num = 0
            for i in range(1, l):
                if it[i] == ',' or it[i] == '}':
                    b.append(num)
                    num = 0
                else:
                    num *= 10
                    num += ord(it[i]) - ord('0')

            sz = len(b)
            b = np.array(b)

    # print(sz)

    button = 0
    arr = np.zeros((sz, buttons), dtype=int)

    for it in a:

        l = len(it)

        if it[0] == '(':
            for i in range(1, l, 2):
                arr[ord(it[i]) - ord('0')][button] = 1

            button += 1

    x = scipy.optimize.linprog(
        [1] * buttons,
        A_eq = arr,
        b_eq = b,
        bounds = (0, None),
        method = "highs",
        integrality = 1
    )

    ans += int(round(x.fun))
    print(round(x.fun))

    # r, c = np.shape(arr)
    # if c > r:
    #     print("c > r")

    # if r > c:
    #     print("r > c")

    # if r == c:
    #     print("r == c")
    #     x = np.linalg.solve(arr, b)
    #     print(x)

    # x = np.linalg.lstsq(arr, b)[0]
    # sum = 0
    # for i in x:
    #     sum += i
    # # print(arr)
    # # print(x)
    # # print(sum)

    # arr = np.transpose(arr)

    # _, inds = sympy.Matrix(arr).T.rref()


    # for d in range(buttons - 1, -1, -1):
    #     if d not in inds:
    #         arr = np.delete(arr, d, 0)

    # arr = np.transpose(arr)

    # if r > c:
    #     for i in range(c, r):
    #         arr = np.append(arr, np.zeros((r, 1)), axis=1)

    # print(arr, b)

    # x = np.linalg.solve(arr, b)
    # print(x)
        

    # print("---")



# a = np.array([
#     #0  1  2  3  4  5
#     [0, 0, 0, 0, 1, 1], 
#     [0, 1, 0, 0, 0, 1], 
#     [0, 0, 1, 1, 1, 0], 
#     [1, 1, 0, 1, 0, 0]
# ])

# _, inds = sympy.Matrix(np.transpose(a)).T.rref()
# print(inds)

# b = np.array([3, 5, 4, 7])
# x = np.linalg.solve(a, b)
# print(x)

print(ans)

#---------------------------
end = time.time()
print("Duration: {}ms".format(int((end - start) * 1000)))
#---------------------------