package data_structures

import (
	"bytes"
	"testing"

	"github.com/stretchr/testify/assert"
)

func TestHashTable(t *testing.T) {
	ht := NewHashTable(4, LINEAR)

	for i := 0; i < 10; i++ {
		ht.Insert(string(rune('A'+i)), "val")
	}

	val, ok := ht.Find("E")
	assert.True(t, ok)
	assert.Equal(t, "val", val)

	removed := ht.Remove("E")
	assert.Equal(t, "val", removed)

	_, ok = ht.Find("E")
	assert.False(t, ok)

	ht.Insert("Z", "newval")
	val, ok = ht.Find("Z")
	assert.True(t, ok)
	assert.Equal(t, "newval", val)

	var buf bytes.Buffer
	ht.SaveBin(&buf)
	ht2 := NewHashTable(4, LINEAR)
	ht2.LoadBin(&buf)
	val, ok = ht2.Find("Z")
	assert.True(t, ok)
	assert.Equal(t, "newval", val)

	buf.Reset()
	ht.SaveText(&buf)
	ht3 := NewHashTable(4, LINEAR)
	ht3.LoadText(&buf)
	val, ok = ht3.Find("A")
	assert.True(t, ok)
}
