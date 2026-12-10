package structures_test

import (
	"os"
	"testing"
	"github.com/stretchr/testify/assert"
	"lab3/structures"
)

func TestArray_PushAndLen(t *testing.T) {
	arr :=  structures.NewArray()
	assert.Equal(t, 0, arr.Len())
	arr.Push("apple")
	arr.Push("banana")
	assert.Equal(t, 2, arr.Len())
}

func TestArray_GetAndReplace(t *testing.T) {
	arr :=  structures.NewArray()
	arr.Push("A")
	arr.Push("B")
	assert.Equal(t, "A", arr.Get(0))
	assert.Equal(t, "B", arr.Get(1))
	assert.Equal(t, "ERROR", arr.Get(5))
	arr.Replace(0, "X")
	assert.Equal(t, "X", arr.Get(0))
}

func TestArray_Del(t *testing.T) {
	arr :=  structures.NewArray()
	arr.Push("A")
	arr.Push("B")
	arr.Push("C")
	assert.True(t, arr.Del(1))
	assert.Equal(t, 2, arr.Len())
	assert.Equal(t, "C", arr.Get(1))
	assert.False(t, arr.Del(10))
}

func TestArray_Insert(t *testing.T) {
	arr := structures.NewArray()
	arr.Push("A")
	arr.Push("C")
	arr.Insert(1, "B")
	assert.Equal(t, "A", arr.Get(0))
	assert.Equal(t, "B", arr.Get(1))
	assert.Equal(t, "C", arr.Get(2))
}

func TestArray_SerializationText(t *testing.T) {
	arr1 := structures.NewArray()
	arr1.Push("hello")
	arr1.Push("world")
	arr1.SerializeText("test_array.txt")

	arr2 := structures.NewArray()
	arr2.DeserializeText("test_array.txt")
	assert.Equal(t, 2, arr2.Len())
	assert.Equal(t, "hello", arr2.Get(0))
	assert.Equal(t, "world", arr2.Get(1))
	os.Remove("test_array.txt")
}

func TestArray_SerializationBinary(t *testing.T) {
	arr1 := structures.NewArray()
	arr1.Push("bin1")
	arr1.Push("bin2")
	arr1.SerializeBinary("test_array.bin")

	arr2 := structures.NewArray()
	arr2.DeserializeBinary("test_array.bin")
	assert.Equal(t, 2, arr2.Len())
	assert.Equal(t, "bin1", arr2.Get(0))
	assert.Equal(t, "bin2", arr2.Get(1))
	os.Remove("test_array.bin")
}

func BenchmarkArray_Push(b *testing.B) {
	arr := structures.NewArray()
	for i := 0; i < b.N; i++ {
		arr.Push("bench")
	}
}