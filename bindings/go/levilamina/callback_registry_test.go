package levilamina

import (
	"sync"
	"sync/atomic"
	"testing"
)

func TestCallbackTokenLookupIsSafeAfterRemoval(t *testing.T) {
	var calls atomic.Int32
	token := registerCallback(func() { calls.Add(1) })
	user := handle(token)

	value, ok := callbackValue(user)
	fn, isFunc := value.(func())
	if !ok || !isFunc {
		t.Fatal("registered callback was not found")
	}
	forgetCallback(token)
	if _, ok := callbackValue(user); ok {
		t.Fatal("forgotten callback token was still found")
	}
	// A callback that already looked up its closure remains valid after unregister.
	fn()
	if got := calls.Load(); got != 1 {
		t.Fatalf("in-flight callback ran %d times; want 1", got)
	}
}

func TestOneShotCallbackTokenCanOnlyBeTakenOnce(t *testing.T) {
	var calls atomic.Int32
	token := registerCallback(func() { calls.Add(1) })
	user := handle(token)

	const workers = 16
	var wg sync.WaitGroup
	var took atomic.Int32
	for i := 0; i < workers; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			if value, ok := takeCallback(user); ok {
				if fn, isFunc := value.(func()); isFunc {
					took.Add(1)
					fn()
				}
			}
		}()
	}
	wg.Wait()
	if got := took.Load(); got != 1 {
		t.Fatalf("token was taken %d times; want 1", got)
	}
	if got := calls.Load(); got != 1 {
		t.Fatalf("one-shot callback ran %d times; want 1", got)
	}
}

func TestScheduledCallbackCompletionAndCancellationReleaseState(t *testing.T) {
	var ran atomic.Int32
	state, token := newScheduledCallback(func() { ran.Add(1) })
	trackScheduledCallback(81, state)
	if value, ok := takeCallback(handle(token)); !ok {
		t.Fatal("scheduled callback token could not be taken")
	} else if got, isState := value.(*scheduledCallback); !isState || got != state {
		t.Fatal("scheduled callback token had the wrong value")
	} else {
		got.run()
	}
	if ran.Load() != 1 {
		t.Fatal("completed task did not run exactly once")
	}
	if callbackExists(token) || scheduledTaskExists(81) {
		t.Fatal("completed task retained callback state")
	}

	cancelled, cancelledToken := newScheduledCallback(func() { ran.Add(1) })
	trackScheduledCallback(82, cancelled)
	cancelScheduledCallback(82)
	if callbackExists(cancelledToken) || scheduledTaskExists(82) {
		t.Fatal("cancelled task retained callback state")
	}
	if ran.Load() != 1 {
		t.Fatal("cancelled task ran")
	}
}

func TestHostReleaseDiscardsOneShotCallbacks(t *testing.T) {
	form := registerCallback(func(string) { t.Fatal("dropped form callback ran") })
	piergoRelease(handle(form))
	if callbackExists(form) {
		t.Fatal("dropped form retained its callback")
	}
	for _, early := range []bool{false, true} {
		state, token := newScheduledCallback(func() { t.Fatal("dropped task ran") })
		// The host can drop a task before schedule_for has returned its ID.
		if early {
			piergoRelease(handle(token))
		}
		trackScheduledCallback(83, state)
		if !early {
			piergoRelease(handle(token))
		}
		if callbackExists(token) || scheduledTaskExists(83) {
			t.Fatal("dropped task retained callback state")
		}
		piergoRelease(handle(token))
		cancelScheduledCallback(83)
		piergoTask(handle(token))
	}
}

func callbackExists(token uintptr) bool {
	callbacks.RLock()
	defer callbacks.RUnlock()
	_, ok := callbacks.entries[token]
	return ok
}

func scheduledTaskExists(id TaskID) bool {
	scheduledCallbacks.Lock()
	defer scheduledCallbacks.Unlock()
	_, ok := scheduledCallbacks.byID[id]
	return ok
}
