package structures

import (
	"encoding/binary"
	"os"
	"strconv"
	"strings"
)

type QNode struct {
	Val  string
	Next *QNode
}

type Queue struct {
	Head *QNode
	Tail *QNode
	Size int
}

func NewQueue() *Queue {
	return &Queue{}
}

func (q *Queue) Push(val string) {
	node := &QNode{Val: val}
	if q.Tail == nil {
		q.Head = node
		q.Tail = node
	} else {
		q.Tail.Next = node
		q.Tail = node
	}
	q.Size++
}

func (q *Queue) Pop() string {
	if q.Head == nil {
		return "EMPTY"
	}
	val := q.Head.Val
	q.Head = q.Head.Next
	if q.Head == nil {
		q.Tail = nil
	}
	q.Size--
	return val
}

func (q *Queue) Front() string {
	if q.Head == nil {
		return "EMPTY"
	}
	return q.Head.Val
}

func (q *Queue) Empty() bool {
	return q.Head == nil
}

func (q *Queue) SerializeText(filename string) error {
	var items []string
	for cur := q.Head; cur != nil; cur = cur.Next {
		items = append(items, cur.Val)
	}
	data := strconv.Itoa(q.Size) + "\n" + strings.Join(items, "\n")
	return os.WriteFile(filename, []byte(data), 0644)
}

func (q *Queue) DeserializeText(filename string) error {
	data, err := os.ReadFile(filename)
	if err != nil {
		return err
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")
	n, _ := strconv.Atoi(lines[0])
	q.Head = nil
	q.Tail = nil
	q.Size = 0
	for i := 0; i < n; i++ {
		q.Push(lines[i+1])
	}
	return nil
}

func (q *Queue) SerializeBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	binary.Write(file, binary.LittleEndian, int32(q.Size))
	for cur := q.Head; cur != nil; cur = cur.Next {
		binary.Write(file, binary.LittleEndian, int32(len(cur.Val)))
		file.WriteString(cur.Val)
	}
	return nil
}

func (q *Queue) DeserializeBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	var n int32
	binary.Read(file, binary.LittleEndian, &n)
	q.Head = nil
	q.Tail = nil
	q.Size = 0
	for i := int32(0); i < n; i++ {
		var length int32
		binary.Read(file, binary.LittleEndian, &length)
		buf := make([]byte, length)
		file.Read(buf)
		q.Push(string(buf))
	}
	return nil
}