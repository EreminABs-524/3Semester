package structures

import (
	"encoding/binary"
	"os"
	"strconv"
	"strings"
)

type SNode struct {
	Val  string
	Next *SNode
}

type SinglyList struct {
	Head *SNode
	Tail *SNode
	Size int
}

func NewSinglyList() *SinglyList {
	return &SinglyList{}
}

func (l *SinglyList) PushHead(val string) {
	node := &SNode{Val: val, Next: l.Head}
	l.Head = node
	if l.Tail == nil {
		l.Tail = node
	}
	l.Size++
}

func (l *SinglyList) PushTail(val string) {
	node := &SNode{Val: val}
	if l.Tail == nil {
		l.Head = node
		l.Tail = node
	} else {
		l.Tail.Next = node
		l.Tail = node
	}
	l.Size++
}

func (l *SinglyList) PushBefore(ref, val string) bool {
	if l.Head == nil {
		return false
	}
	if l.Head.Val == ref {
		l.PushHead(val)
		return true
	}
	cur := l.Head
	for cur.Next != nil && cur.Next.Val != ref {
		cur = cur.Next
	}
	if cur.Next != nil {
		node := &SNode{Val: val, Next: cur.Next}
		cur.Next = node
		l.Size++
		return true
	}
	return false
}

func (l *SinglyList) PushAfter(ref, val string) bool {
	cur := l.Head
	for cur != nil && cur.Val != ref {
		cur = cur.Next
	}
	if cur != nil {
		node := &SNode{Val: val, Next: cur.Next}
		cur.Next = node
		if cur == l.Tail {
			l.Tail = node
		}
		l.Size++
		return true
	}
	return false
}

func (l *SinglyList) DelHead() bool {
	if l.Head == nil {
		return false
	}
	l.Head = l.Head.Next
	if l.Head == nil {
		l.Tail = nil
	}
	l.Size--
	return true
}

func (l *SinglyList) DelTail() bool {
	if l.Head == nil {
		return false
	}
	if l.Head == l.Tail {
		l.Head = nil
		l.Tail = nil
		l.Size--
		return true
	}
	cur := l.Head
	for cur.Next != l.Tail {
		cur = cur.Next
	}
	cur.Next = nil
	l.Tail = cur
	l.Size--
	return true
}

func (l *SinglyList) DelValue(val string) bool {
	if l.Head == nil {
		return false
	}
	if l.Head.Val == val {
		return l.DelHead()
	}
	cur := l.Head
	for cur.Next != nil && cur.Next.Val != val {
		cur = cur.Next
	}
	if cur.Next != nil {
		if cur.Next == l.Tail {
			l.Tail = cur
		}
		cur.Next = cur.Next.Next
		l.Size--
		return true
	}
	return false
}

func (l *SinglyList) DelBefore(ref string) bool {
	if l.Head == nil || l.Head.Val == ref || l.Head.Next == nil {
		return false
	}
	if l.Head.Next.Val == ref {
		return l.DelHead()
	}
	prev := l.Head
	cur := l.Head.Next
	for cur.Next != nil && cur.Next.Val != ref {
		prev = cur
		cur = cur.Next
	}
	if cur.Next != nil {
		prev.Next = cur.Next
		l.Size--
		return true
	}
	return false
}

func (l *SinglyList) DelAfter(ref string) bool {
	cur := l.Head
	for cur != nil && cur.Val != ref {
		cur = cur.Next
	}
	if cur != nil && cur.Next != nil {
		if cur.Next == l.Tail {
			l.Tail = cur
		}
		cur.Next = cur.Next.Next
		l.Size--
		return true
	}
	return false
}

func (l *SinglyList) GetHead() string {
	if l.Head == nil {
		return "EMPTY"
	}
	return l.Head.Val
}

func (l *SinglyList) GetTail() string {
	if l.Tail == nil {
		return "EMPTY"
	}
	return l.Tail.Val
}

func (l *SinglyList) GetIndex(idx int) string {
	if idx < 0 || idx >= l.Size {
		return "ERROR"
	}
	cur := l.Head
	for i := 0; i < idx; i++ {
		cur = cur.Next
	}
	return cur.Val
}

func (l *SinglyList) Search(val string) int {
	cur := l.Head
	i := 0
	for cur != nil {
		if cur.Val == val {
			return i
		}
		cur = cur.Next
		i++
	}
	return -1
}

func (l *SinglyList) SerializeText(filename string) error {
	var items []string
	for cur := l.Head; cur != nil; cur = cur.Next {
		items = append(items, cur.Val)
	}
	data := strconv.Itoa(l.Size) + "\n" + strings.Join(items, "\n")
	return os.WriteFile(filename, []byte(data), 0644)
}

func (l *SinglyList) DeserializeText(filename string) error {
	data, err := os.ReadFile(filename)
	if err != nil {
		return err
	}
	lines := strings.Split(strings.TrimSpace(string(data)), "\n")
	n, _ := strconv.Atoi(lines[0])
	l.Head = nil
	l.Tail = nil
	l.Size = 0
	for i := 0; i < n; i++ {
		l.PushTail(lines[i+1])
	}
	return nil
}

func (l *SinglyList) SerializeBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	binary.Write(file, binary.LittleEndian, int32(l.Size))
	for cur := l.Head; cur != nil; cur = cur.Next {
		binary.Write(file, binary.LittleEndian, int32(len(cur.Val)))
		file.WriteString(cur.Val)
	}
	return nil
}

func (l *SinglyList) DeserializeBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	var n int32
	binary.Read(file, binary.LittleEndian, &n)
	l.Head = nil
	l.Tail = nil
	l.Size = 0
	for i := int32(0); i < n; i++ {
		var length int32
		binary.Read(file, binary.LittleEndian, &length)
		buf := make([]byte, length)
		file.Read(buf)
		l.PushTail(string(buf))
	}
	return nil
}