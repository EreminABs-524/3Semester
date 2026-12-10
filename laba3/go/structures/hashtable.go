package structures

import (
	"bufio"
	"encoding/binary"
	"fmt"
	"os"
	"strings"
)

type BloomFilter struct {
	Bits uint32
}

func (b *BloomFilter) hash(key string) int {
	h := 0
	for _, c := range key {
		h = h*31 + int(c)
	}
	return h % 32
}

func (b *BloomFilter) Add(key string) {
	b.Bits |= (1 << b.hash(key))
}

func (b *BloomFilter) MightContain(key string) bool {
	return (b.Bits & (1 << b.hash(key))) != 0
}

type ChainNode struct {
	Key   string
	Value string
	Next  *ChainNode
}

type HashTableChaining struct {
	Table    []*ChainNode
	Capacity int
	Size     int
	Bloom    BloomFilter
}

func NewHashTableChaining() *HashTableChaining {
	return &HashTableChaining{
		Table:    make([]*ChainNode, 16),
		Capacity: 16,
	}
}

func (h *HashTableChaining) hash(key string) int {
	hc := 0
	for _, c := range key {
		hc = hc*31 + int(c)
	}
	return hc % h.Capacity
}

func (h *HashTableChaining) Insert(key, value string) {
	h.Bloom.Add(key)
	idx := h.hash(key)
	cur := h.Table[idx]
	for cur != nil {
		if cur.Key == key {
			cur.Value = value
			return
		}
		cur = cur.Next
	}
	h.Table[idx] = &ChainNode{Key: key, Value: value, Next: h.Table[idx]}
	h.Size++
}

func (h *HashTableChaining) Get(key string) string {
	if !h.Bloom.MightContain(key) {
		return "NOT_FOUND"
	}
	cur := h.Table[h.hash(key)]
	for cur != nil {
		if cur.Key == key {
			return cur.Value
		}
		cur = cur.Next
	}
	return "NOT_FOUND"
}

func (h *HashTableChaining) Remove(key string) bool {
	idx := h.hash(key)
	var prev *ChainNode
	cur := h.Table[idx]
	for cur != nil {
		if cur.Key == key {
			if prev != nil {
				prev.Next = cur.Next
			} else {
				h.Table[idx] = cur.Next
			}
			h.Size--
			return true
		}
		prev = cur
		cur = cur.Next
	}
	return false
}

func (h *HashTableChaining) SerializeText(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	fmt.Fprintf(file, "%d\n", h.Size)
	for i := 0; i < h.Capacity; i++ {
		cur := h.Table[i]
		for cur != nil {
			fmt.Fprintf(file, "%s %s\n", cur.Key, cur.Value)
			cur = cur.Next
		}
	}
	return nil
}

func (h *HashTableChaining) DeserializeText(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	for i := 0; i < h.Capacity; i++ {
		h.Table[i] = nil
	}
	h.Size = 0
	scanner := bufio.NewScanner(file)
	scanner.Scan()
	var n int
	fmt.Sscanf(scanner.Text(), "%d", &n)
	for i := 0; i < n; i++ {
		scanner.Scan()
		parts := strings.Fields(scanner.Text())
		if len(parts) >= 2 {
			h.Insert(parts[0], parts[1])
		}
	}
	return nil
}

func (h *HashTableChaining) SerializeBinary(filename string) error {
	file, err := os.Create(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	binary.Write(file, binary.LittleEndian, int32(h.Size))
	for i := 0; i < h.Capacity; i++ {
		cur := h.Table[i]
		for cur != nil {
			binary.Write(file, binary.LittleEndian, int32(len(cur.Key)))
			file.WriteString(cur.Key)
			binary.Write(file, binary.LittleEndian, int32(len(cur.Value)))
			file.WriteString(cur.Value)
			cur = cur.Next
		}
	}
	return nil
}

func (h *HashTableChaining) DeserializeBinary(filename string) error {
	file, err := os.Open(filename)
	if err != nil {
		return err
	}
	defer file.Close()
	for i := 0; i < h.Capacity; i++ {
		h.Table[i] = nil
	}
	h.Size = 0
	var n int32
	binary.Read(file, binary.LittleEndian, &n)
	for i := int32(0); i < n; i++ {
		var klen, vlen int32
		binary.Read(file, binary.LittleEndian, &klen)
		kbuf := make([]byte, klen)
		file.Read(kbuf)
		binary.Read(file, binary.LittleEndian, &vlen)
		vbuf := make([]byte, vlen)
		file.Read(vbuf)
		h.Insert(string(kbuf), string(vbuf))
	}
	return nil
}