package levilamina

/*
#include "sdk/abi.h"
#include "slots_gen.h"
#include "glue.h"
*/
import "C"

import (
	"errors"
	"runtime/cgo"
	"time"
)

// GamingStatus is the server's life stage, as LeviLamina reports it.
type GamingStatus int32

// The stages of GamingStatus, in the order a server passes through them.
const (
	StatusDefault  GamingStatus = 0
	StatusStarting GamingStatus = 1
	StatusRunning  GamingStatus = 2
	StatusStopping GamingStatus = 3
)

// Status reports the server's life stage. Safe from any goroutine.
func Status() (GamingStatus, error) {
	if api == nil || !bool(C.piergo_has_gaming_status(api)) {
		return 0, notProvided("gaming_status")
	}
	return GamingStatus(C.piergo_call_gaming_status(api)), nil
}

// TaskID names a scheduled task, for Cancel.
type TaskID uint64

// Schedule runs fn on the server thread as soon as it can. Safe from any goroutine: most of
// the host is server-thread only, and this is how a goroutine gets back onto that thread.
//
// The task belongs to this mod: if the mod unloads first, the host drops it and fn never
// runs, so nothing calls into a DLL that is gone.
func Schedule(fn func()) (TaskID, error) {
	if api == nil || !bool(C.piergo_has_schedule_for(api)) {
		return 0, notProvided("schedule_for")
	}
	state, token := newScheduledCallback(fn)
	id := uint64(C.piergo_call_schedule_for(api, self, C.piergo_task_cb(), handle(token), C.piergo_release_cb()))
	if id == 0 {
		state.cancel()
		return 0, errors.New("the host refused the task")
	}
	task := TaskID(id)
	trackScheduledCallback(task, state)
	return task, nil
}

// ScheduleAfter runs fn on the server thread once d has passed, under the same ownership as
// Schedule. Safe from any goroutine.
func ScheduleAfter(d time.Duration, fn func()) (TaskID, error) {
	if api == nil || !bool(C.piergo_has_schedule_after_for(api)) {
		return 0, notProvided("schedule_after_for")
	}
	ms := d.Milliseconds()
	if ms < 0 {
		ms = 0
	}
	state, token := newScheduledCallback(fn)
	id := uint64(C.piergo_call_schedule_after_for(api, self, C.piergo_task_cb(), handle(token), C.uint64_t(ms), C.piergo_release_cb()))
	if id == 0 {
		state.cancel()
		return 0, errors.New("the host refused the task")
	}
	task := TaskID(id)
	trackScheduledCallback(task, state)
	return task, nil
}

// Cancel voids a task that has not run. It reports false for a task that already ran, was
// cancelled, or is not this mod's. A confirmed cancellation also releases its callback.
func Cancel(task TaskID) (bool, error) {
	if api == nil || !bool(C.piergo_has_schedule_cancel(api)) {
		return false, notProvided("schedule_cancel")
	}
	cancelled := bool(C.piergo_call_schedule_cancel(api, self, C.uint64_t(task)))
	if cancelled {
		cancelScheduledCallback(task)
	}
	return cancelled, nil
}

// PendingTasks counts this mod's tasks that have not run, which an Unload can check is 0.
// A host that cannot count returns an error, which that check receives in place of a 0.
func PendingTasks() (uint32, error) {
	if api == nil || !bool(C.piergo_has_schedule_pending_count(api)) {
		return 0, notProvided("schedule_pending_count")
	}
	return uint32(C.piergo_call_schedule_pending_count(api, self)), nil
}

// ModsRoot returns the mods root directory path where LeviLamina loads mods from.
// This is typically "C:\BDS\mods" on Windows. Mods can use this to construct paths
// to their own directories instead of hardcoding "plugins/" or "mods/".
func ModsRoot() (string, error) {
	if api == nil || !bool(C.piergo_has_get_mods_root(api)) {
		return "", notProvided("get_mods_root")
	}
	col := &collector{}
	h := cgo.NewHandle(col)
	defer h.Delete()
	ok := bool(C.piergo_call_get_mods_root(api, handle(uintptr(h)), C.piergo_str_sink()))
	if !ok || len(col.items) == 0 {
		return "", errors.New("host could not read mods root directory")
	}
	return col.items[0], nil
}

// LoadedMod describes a loaded Pier mod.
type LoadedMod struct {
	Name    string // The mod's name from its manifest
	Version string // The mod's version string
	Dir     string // The mod's installation directory
}

// LoadedMods lists all currently loaded Pier mods with their name, version, and directory.
func LoadedMods() ([]LoadedMod, error) {
	if api == nil || !bool(C.piergo_has_list_loaded_mods(api)) {
		return nil, notProvided("list_loaded_mods")
	}
	col := &collector{}
	h := cgo.NewHandle(col)
	defer h.Delete()
	ok := bool(C.piergo_call_list_loaded_mods(api, handle(uintptr(h)), C.piergo_str_sink()))
	if !ok {
		return nil, errors.New("host could not list loaded mods")
	}
	mods := make([]LoadedMod, 0, len(col.items))
	for _, snbt := range col.items {
		mod, err := parseLoadedModSNBT(snbt)
		if err != nil {
			return nil, err
		}
		mods = append(mods, mod)
	}
	return mods, nil
}

func parseLoadedModSNBT(snbt string) (LoadedMod, error) {
	value, err := ParseSNBT(snbt)
	if err != nil {
		return LoadedMod{}, errors.New("malformed loaded mod SNBT: " + err.Error())
	}
	if value.Kind != NbtCompound {
		return LoadedMod{}, errors.New("loaded mod SNBT is not a compound")
	}
	read := func(field string) (string, error) {
		v, ok := value.Map[field]
		if !ok {
			return "", errors.New("missing field: " + field)
		}
		if v == nil || v.Kind != NbtString {
			return "", errors.New("field is not a string: " + field)
		}
		return v.Str, nil
	}
	name, err := read("name")
	if err != nil {
		return LoadedMod{}, err
	}
	version, err := read("version")
	if err != nil {
		return LoadedMod{}, err
	}
	dir, err := read("dir")
	if err != nil {
		return LoadedMod{}, err
	}
	return LoadedMod{Name: name, Version: version, Dir: dir}, nil
}

// ListEvents lists every event id this host can subscribe to. Server thread only.
func ListEvents() ([]string, error) {
	if api == nil || !bool(C.piergo_has_list_events(api)) {
		return nil, notProvided("list_events")
	}
	col := &collector{}
	h := cgo.NewHandle(col)
	defer h.Delete()
	C.piergo_call_list_events(api, handle(uintptr(h)), C.piergo_str_sink())
	return col.items, nil
}
