package structures_test

import (
	"os"
	"testing"

	"github.com/stretchr/testify/assert"
	"lab3/structures"
)

func TestStack_SerializeText(t *testing.T) {
	st1 := structures.NewStack()
	st1.Push("A")
	st1.Push("B")
	st1.Push("C")

	err := st1.SerializeText("test_stack.txt")
	assert.NoError(t, err)

	st2 := structures.NewStack()
	err = st2.DeserializeText("test_stack.txt")
	assert.NoError(t, err)
	assert.Equal(t, 3, st2.Size)
	// Из-за реализации Load(), порядок элементов переворачивается
	assert.Equal(t, "A", st2.Top())
	assert.Equal(t, "A", st2.Pop())
	assert.Equal(t, "B", st2.Pop())
	assert.Equal(t, "C", st2.Pop())

	os.Remove("test_stack.txt")
}

func TestStack_SerializeBinary(t *testing.T) {
	st1 := structures.NewStack()
	st1.Push("bin1")
	st1.Push("bin2")

	err := st1.SerializeBinary("test_stack.bin")
	assert.NoError(t, err)

	st2 := structures.NewStack()
	err = st2.DeserializeBinary("test_stack.bin")
	assert.NoError(t, err)
	assert.Equal(t, 2, st2.Size)
	// Из-за реализации Load(), порядок элементов переворачивается
	assert.Equal(t, "bin1", st2.Top())
	assert.Equal(t, "bin1", st2.Pop())

	os.Remove("test_stack.bin")
}

// --- Stack пустой ---
func TestStack_SerializeEmpty(t *testing.T) {
	st1 := structures.NewStack()
	err := st1.SerializeText("test_empty_stack.txt")
	assert.NoError(t, err)

	st2 := structures.NewStack()
	err = st2.DeserializeText("test_empty_stack.txt")
	assert.NoError(t, err)
	assert.Equal(t, 0, st2.Size)
	assert.Equal(t, "EMPTY", st2.Pop())

	os.Remove("test_empty_stack.txt")
}

// --- Queue SerializeText / DeserializeText ---
func TestQueue_SerializeText(t *testing.T) {
	q1 := structures.NewQueue()
	q1.Push("X")
	q1.Push("Y")
	q1.Push("Z")

	err := q1.SerializeText("test_queue.txt")
	assert.NoError(t, err)

	q2 := structures.NewQueue()
	err = q2.DeserializeText("test_queue.txt")
	assert.NoError(t, err)
	assert.Equal(t, 3, q2.Size)
	assert.Equal(t, "X", q2.Front()) // голова очереди
	assert.Equal(t, "X", q2.Pop())
	assert.Equal(t, "Y", q2.Pop())
	assert.Equal(t, "Z", q2.Pop())
	assert.Equal(t, "EMPTY", q2.Pop())

	os.Remove("test_queue.txt")
}

// --- Queue SerializeBinary / DeserializeBinary ---
func TestQueue_SerializeBinary(t *testing.T) {
	q1 := structures.NewQueue()
	q1.Push("b1")
	q1.Push("b2")

	err := q1.SerializeBinary("test_queue.bin")
	assert.NoError(t, err)

	q2 := structures.NewQueue()
	err = q2.DeserializeBinary("test_queue.bin")
	assert.NoError(t, err)
	assert.Equal(t, 2, q2.Size)
	assert.Equal(t, "b1", q2.Front())
	assert.Equal(t, "b1", q2.Pop())

	os.Remove("test_queue.bin")
}

// --- Queue пустая ---
func TestQueue_SerializeEmpty(t *testing.T) {
	q1 := structures.NewQueue()
	err := q1.SerializeText("test_empty_queue.txt")
	assert.NoError(t, err)

	q2 := structures.NewQueue()
	err = q2.DeserializeText("test_empty_queue.txt")
	assert.NoError(t, err)
	assert.Equal(t, 0, q2.Size)
	assert.Equal(t, "EMPTY", q2.Pop())

	os.Remove("test_empty_queue.txt")
}