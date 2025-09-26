# Sorting Algorithms in C++

This project demonstrates the implementation of popular sorting algorithms in **C++**.  
The program sorts an integer array using **Merge Sort, Selection Sort, Bubble Sort, and Insertion Sort**.  
It also prints the intermediate and final sorted arrays for verification.  

---

## 📌 Features
- **Bubble Sort** – Repeatedly swaps adjacent elements if they are in the wrong order, with an optimization to stop early if no swaps occur.  
- **Insertion Sort** – Builds the sorted array one element at a time by placing each element in its correct position.  
- **Selection Sort** – Repeatedly selects the smallest element from the unsorted part and places it at the beginning.  
- **Merge Sort** – A divide-and-conquer algorithm that recursively splits the array and merges the sorted halves.  

---

## 🛠️ Code Structure
- `display()` → Utility function to print the array.  
- `Bubble_Sort()` → Implementation of Bubble Sort.  
- `Insertion_Sort()` → Implementation of Insertion Sort.  
- `selection_sort()` → Implementation of Selection Sort.  
- `mergeSort()` & `merge()` → Implementation of Merge Sort.  
- `solve()` → Calls and tests all sorting algorithms on the array `{4, 2, 5, 1, 3}`.  
- `main()` → Entry point of the program.  

---

## ▶️ Example Output
Original array:
4 2 5 1 3

After Merge Sort:
1 2 3 4 5

After Selection Sort:
1 2 3 4 5

After Bubble Sort:
1 2 3 4 5

After Insertion Sort:
1 2 3 4 5
