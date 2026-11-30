package src

import (
	"strconv"
	"strings"
)

type StackNode struct {
	Val  string
	Next *StackNode
}

type Stack struct {
	Head *StackNode
}

func (s *Stack) Push(val string) { s.Head = &StackNode{Val: val, Next: s.Head} }
func (s *Stack) Pop() string {
	if s.Head == nil { return "EMPTY" }
	v := s.Head.Val; s.Head = s.Head.Next; return v
}
func (s *Stack) Top() string {
	if s.Head == nil { return "EMPTY" }; return s.Head.Val
}
func (s *Stack) IsEmpty() bool { return s.Head == nil }

func (s *Stack) Save() string {
	var parts []string
	cur := s.Head
	for cur != nil {
		parts = append([]string{cur.Val}, parts...)
		cur = cur.Next
	}
	return strconv.Itoa(len(parts)) + " " + strings.Join(parts, " ")
}

func (s *Stack) Load(tokens []string) {
	s.Head = nil
	for i := len(tokens) - 1; i >= 0; i-- {
		s.Push(tokens[i])
	}
}