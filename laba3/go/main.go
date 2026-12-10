package main

import (
	"fmt"
	"lab3/structures"
)

func main() {
	fmt.Println("=== Lab 3 OOP Demo ===")
	
	arr := structures.NewArray()
	arr.Push("Hello")
	arr.Push("World")
	fmt.Printf("Array: %v\n", arr)
	
	list := structures.NewSinglyList()
	list.PushTail("A")
	list.PushTail("B")
	list.PushTail("C")
	fmt.Printf("List size: %d\n", list.Size)
	
	tree := structures.NewBST()
	tree.Insert(10)
	tree.Insert(5)
	tree.Insert(15)
	fmt.Printf("BST IsFull: %v\n", tree.IsFull())
}