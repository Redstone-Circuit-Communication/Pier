"""Generate the shared event reference from the SDK, hooks and bilingual payload notes."""
from pathlib import Path
import re

from .model import ROOT


def catalog():
    root = Path(ROOT)
    source = (root / 'bindings/rust/pier-rs/src/plugin/event/names.rs').read_text(encoding='utf-8')
    names = {v.split('::')[-1]: (k, v) for k, v in re.findall(
        r'pub const (\w+): &str =\s*"([^"]+)";', source)}
    cancellable = set(re.findall(r'"(\w+Event)"', source.split('const CANCELLABLE:', 1)[1].split('];', 1)[0]))
    observed = set(re.findall(r'\("(\w+Event)"', source.split('const OBSERVE_ONLY:', 1)[1].split('];', 1)[0]))
    package = root / 'packages/pier-hooks'
    build = (package / 'xmake.lua').read_text(encoding='utf-8')
    client_branch = build.split('if is_config("target_type", "client") then', 1)[1].split('else', 1)[0]
    client_files = set(re.findall(r'"(src/[^"*]+\.cpp)"', client_branch))
    if not client_files:
        raise ValueError('Cannot determine which hooks the Pier client builds')
    hooks, client_hooks = set(), set()
    for path in (root / 'packages/pier-hooks/src').rglob('*.cpp'):
        text = re.sub(r'/\*.*?\*/|//[^\n]*', '', path.read_text(encoding='utf-8'), flags=re.S)
        declared = set(re.findall(r'HookEventDef\s+\w+\s*\{\s*"(\w+Event)"', text))
        hooks.update(declared)
        if path.relative_to(package).as_posix() in client_files:
            client_hooks.update(declared)
    synthetic = {v for _, v in names.values() if '::' not in v}
    if hooks != synthetic:
        raise ValueError(f'Hook definitions and SDK event names disagree: {sorted(hooks ^ synthetic)}')
    groups = []
    seen = set()
    for line in Path(__file__).with_name('events.txt').read_text(encoding='utf-8').splitlines():
        if not line or line.startswith('#'):
            continue
        if line.startswith('['):
            slug, en, zh = line[1:-1].split('|')
            rows = []
            groups.append((slug, en, zh, rows))
            continue
        key, en, zh, fields, *edits = line.split('|')
        leaf = key.removeprefix('+')
        if leaf in seen or len(edits) > 1 or not (en and zh and fields):
            raise ValueError(f'Invalid event row: {line}')
        seen.add(leaf)
        if key.startswith('+'):
            if leaf in names or f'"{leaf}"' not in source.split('pub fn registry_leaf', 1)[1]:
                raise ValueError(f'Check the LL registry mapping for {key}')
            constant, event_id = None, 'll::event::' + leaf
        else:
            constant, event_id = names[leaf]
            if (leaf in cancellable) == (leaf in observed):
                raise ValueError(f'Missing or conflicting cancellation policy for {leaf}')
        side = ('both' if leaf in client_hooks else 'bds') if leaf in synthetic else (
            'client' if slug == 'client' else 'registry')
        rows.append((side, leaf, constant, event_id, en, zh, fields.replace('@', 'x y z dim'),
                     leaf in cancellable, edits[0] if edits else ''))
    if names.keys() - seen:
        raise ValueError(f'Events missing from events.txt: {sorted(names.keys() - seen)}')
    return groups


def event_link(lang, prefix=''):
    title = '事件速查表' if lang == 'zh' else 'Event reference'
    summary = ('按触发时机查订阅 ID、SNBT 字段、取消与写回规则，含 Go、Zig、C++ 和 Rust 示例。'
               if lang == 'zh' else 'Look up subscription IDs, SNBT fields, cancellation and edits. Includes Go, Zig, C++ and Rust examples.')
    return f'**[{title}]({prefix}events.md)** · {summary}'


def reference(groups, lang):
    chinese = lang == 'zh'
    def tr(en, zh):
        return zh if chinese else en

    total = sum(len(rows) for slug, _, _, rows in groups if slug != 'bases')
    intro = Path(__file__).with_name(f'events.{lang}.md').read_text(encoding='utf-8')
    out = [intro.rstrip().replace('{count}', str(total)), '', '<div class="pier-events" markdown="1">', '']
    for slug, en, zh, rows in groups:
        out.extend(['<div class="pier-event-group" markdown="1">', '',
                    f'## {tr(en, zh)} {{#{slug}}}', '',
                    tr('| Subscription ID / Rust constant | When | Reply | Key SNBT fields |',
                       '| 订阅 ID / Rust 常量 | 触发时机 | 回写 | SNBT 主要字段 |'), '|---|---|---|---|'])
        for side, leaf, constant, event_id, en, zh, fields, cancel, edit in rows:
            base = slug == 'bases'
            kind = 'base' if base else 'cancel' if cancel else 'edit' if edit else 'observe'
            name = f'<span id="{leaf}" data-reply="{kind}" data-side="{side}"></span>`{event_id}`'
            if side in ('both', 'bds'):
                label = tr('BDS + client', 'BDS + 客户端') if side == 'both' else 'BDS'
                name += f'<br><small>{label}</small> '
            elif constant:
                name += '<br>'
            if constant:
                name += f'[`{constant}`](rust/event-names.md#{constant})'
            response = tr('Base type', '基类') if base else tr('Cancel', '可取消') if cancel else ''
            if edit:
                action = edit.startswith('action:')
                response += '<br>' if response else ''
                response += '`action` → ' if action else tr('Edit ', '可改 ')
                response += ' '.join(f'`{v}`' for v in edit.removeprefix('action:').split())
            if not response:
                response = tr('Observe', '只读')
            keys = ' '.join(f'`{field}`' for field in fields.split())
            out.append(f'| {name} | {tr(en, zh)} | {response} | {keys} |')
        out.extend(['', '</div>', ''])
    notes = Path(__file__).with_name(f'events.notes.{lang}.md').read_text(encoding='utf-8')
    examples = Path(__file__).with_name('events.examples.md').read_text(encoding='utf-8')
    return '\n'.join(out + ['</div>', '', notes.rstrip(), '', examples])
