package src

import (
	"strconv"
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

func (q *Queue) Push(val string) {
	node := &QNode{Val: val}
	if q.Head == nil { 
		q.Head, q.Tail = node, node 
	} else { 
		q.Tail.Next = node; q.Tail = node 
	}
	q.Size++
}

func (q *Queue) Pop() string {
	if q.Head == nil { return "EMPTY" }
	v := q.Head.Val; q.Head = q.Head.Next
	if q.Head == nil { q.Tail = nil }
	q.Size--; return v
}

func (q *Queue) Save() string {
	res := strconv.Itoa(q.Size)
	cur := q.Head
	for cur != nil { res += " " + cur.Val; cur = cur.Next }
	return res
}

func (q *Queue) Load(tokens []string) {
	q.Head, q.Tail, q.Size = nil, nil, 0
	for _, t := range tokens { q.Push(t) }
}