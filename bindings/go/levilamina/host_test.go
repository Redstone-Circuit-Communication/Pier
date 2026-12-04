package levilamina

import "testing"

func TestParseLoadedModSNBTEscapes(t *testing.T) {
	got, err := parseLoadedModSNBT(`{"name":"a\"b\\c\n\u0001","version":"1.2.3","dir":"C:\\mods\\x"}`)
	if err != nil {
		t.Fatal(err)
	}
	if got.Name != "a\"b\\c\n\x01" {
		t.Errorf("Name = %q", got.Name)
	}
	if got.Version != "1.2.3" {
		t.Errorf("Version = %q", got.Version)
	}
	if got.Dir != `C:\mods\x` {
		t.Errorf("Dir = %q", got.Dir)
	}
}

func TestParseLoadedModSNBTRejectsInvalidFields(t *testing.T) {
	for _, input := range []string{
		`{"name":"only name"}`,
		`{"name":1,"version":"1.2.3","dir":"mods/x"}`,
		`{"name":"x","version":"1.2.3","dir":"mods/x"} trailing`,
	} {
		if _, err := parseLoadedModSNBT(input); err == nil {
			t.Errorf("parseLoadedModSNBT(%q) unexpectedly succeeded", input)
		}
	}
}

func TestCheckedCIntLengthRejectsTruncation(t *testing.T) {
	if got := checkedCIntLength(maxCIntLength); uint64(got) != maxCIntLength {
		t.Fatalf("checkedCIntLength(max) = %d", got)
	}
	defer func() {
		if recover() == nil {
			t.Fatal("checkedCIntLength accepted a value above C.int's maximum")
		}
	}()
	checkedCIntLength(maxCIntLength + 1)
}
