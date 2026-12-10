package structures

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"os"
	"strconv"
	"strings"
)

type TNode struct {
	Val   int
	Left  *TNode
	Right *TNode
}

type BST struct {
	Root *TNode
}

func NewBST() *BST {
	return &BST{}
}

func (t *BST) Insert(val int) int {
	return insertRec(&t.Root, val, 1)
}

func insertRec(node **TNode, val int, depth int) int {
	if *node == nil {
		*node = &TNode{Val: val}
		return depth
	}
	if val == (*node).Val {
		return -1
	}
	if val < (*node).Val {
		return insertRec(&(*node).Left, val, depth+1)
	}
	return insertRec(&(*node).Right, val, depth+1)
}

func (t *BST) Search(val int) bool {
	cur := t.Root
	for cur != nil {
		if val == cur.Val {
			return true
		}
		if val < cur.Val {
			cur = cur.Left
		} else {
			cur = cur.Right
		}
	}
	return false
}

func (t *BST) IsFull() bool {
	return isFullRec(t.Root)
}

func isFullRec(node *TNode) bool {
	if node == nil {
		return true
	}
	if (node.Left == nil && node.Right != nil) || (node.Left != nil && node.Right == nil) {
		return false
	}
	return isFullRec(node.Left) && isFullRec(node.Right)
}

func (t *BST) SerializeText(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	if t.Root == nil {
		fmt.Fprintln(file, 0)
		return nil
	}
	tokens := []string{}
	queue := []*TNode{t.Root}
	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]
		if cur != nil {
			tokens = append(tokens, strconv.Itoa(cur.Val))
			queue = append(queue, cur.Left, cur.Right)
		} else {
			tokens = append(tokens, "#")
		}
	}
	fmt.Fprintln(file, len(tokens))
	fmt.Fprintln(file, strings.Join(tokens, "\n"))
	return nil
}

func (t *BST) DeserializeText(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	scanner := bufio.NewScanner(file)
	scanner.Scan()
	n, _ := strconv.Atoi(scanner.Text())
	if n == 0 {
		t.Root = nil
		return nil
	}
	tokens := []string{}
	for i := 0; i < n; i++ {
		scanner.Scan()
		tokens = append(tokens, scanner.Text())
	}
	val, _ := strconv.Atoi(tokens[0])
	t.Root = &TNode{Val: val}
	queue := []*TNode{t.Root}
	i := 1
	for len(queue) > 0 && i < len(tokens) {
		cur := queue[0]
		queue = queue[1:]
		if i < len(tokens) && tokens[i] != "#" {
			v, _ := strconv.Atoi(tokens[i])
			cur.Left = &TNode{Val: v}
			queue = append(queue, cur.Left)
		}
		i++
		if i < len(tokens) && tokens[i] != "#" {
			v, _ := strconv.Atoi(tokens[i])
			cur.Right = &TNode{Val: v}
			queue = append(queue, cur.Right)
		}
		i++
	}
	return nil
}

func (t *BST) SerializeBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	if t.Root == nil {
		binary.Write(file, binary.LittleEndian, int32(0))
		return nil
	}
	tokens := []int{}
	nulls := []bool{}
	queue := []*TNode{t.Root}
	for len(queue) > 0 {
		cur := queue[0]
		queue = queue[1:]
		if cur != nil {
			tokens = append(tokens, cur.Val)
			nulls = append(nulls, false)
			queue = append(queue, cur.Left, cur.Right)
		} else {
			tokens = append(tokens, 0)
			nulls = append(nulls, true)
		}
	}
	binary.Write(file, binary.LittleEndian, int32(len(tokens)))
	for i := range tokens {
		if nulls[i] {
			binary.Write(file, binary.LittleEndian, byte(0))
		} else {
			binary.Write(file, binary.LittleEndian, byte(1))
			binary.Write(file, binary.LittleEndian, int32(tokens[i]))
		}
	}
	return nil
}

func (t *BST) DeserializeBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	var n int32
	binary.Read(file, binary.LittleEndian, &n)
	if n == 0 {
		t.Root = nil
		return nil
	}
	vals := make([]int, n)
	nulls := make([]bool, n)
	for i := int32(0); i < n; i++ {
		var flag byte
		binary.Read(file, binary.LittleEndian, &flag)
		nulls[i] = (flag == 0)
		if !nulls[i] {
			var v int32
			binary.Read(file, binary.LittleEndian, &v)
			vals[i] = int(v)
		}
	}
	t.Root = &TNode{Val: vals[0]}
	queue := []*TNode{t.Root}
	i := 1
	for len(queue) > 0 && i < int(n) {
		cur := queue[0]
		queue = queue[1:]
		if i < int(n) && !nulls[i] {
			cur.Left = &TNode{Val: vals[i]}
			queue = append(queue, cur.Left)
		}
		i++
		if i < int(n) && !nulls[i] {
			cur.Right = &TNode{Val: vals[i]}
			queue = append(queue, cur.Right)
		}
		i++
	}
	return nil
}