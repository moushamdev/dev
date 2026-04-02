# python lists allow each element to be of different type so although the pointers are stored contiguously, the objects are not
# numpy array solves this by allowing single type element having n dimensional array

import numpy as np

a = np.array([1, 2, 3]) # default dtype is int32 although we can have int16, int8 etc by dtype = 'int16' or so
print(a) # [1 2 3]

b = np.array([[9.0, 8.0, 7.0], [6.0, 5.0, 3]]) # NumPy automatically upcasts to common dtype
print(b.ndim) # 2
print(b.shape) # (2, 3)
print(a.shape) # (3,)
print(a.dtype) # int32
