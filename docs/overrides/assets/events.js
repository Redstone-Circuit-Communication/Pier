// Keep the complete table readable when JavaScript or the clipboard is unavailable.
(() => {
  const root = document.querySelector('.pier-events');
  if (!root) return;
  const zh = document.documentElement.lang.startsWith('zh');
  const t = (en, cn) => zh ? cn : en;
  const bar = document.createElement('div');
  bar.className = 'pier-event-filters';
  const search = document.createElement('input');
  search.type = 'search';
  search.placeholder = t('Search ID, field or trigger', '搜索事件 ID、字段或触发时机');
  search.setAttribute('aria-label', search.placeholder);
  const choose = (values) => {
    const select = document.createElement('select');
    for (const [value, label] of Object.entries(values)) select.add(new Option(label, value));
    select.setAttribute('aria-label', select.options[0].text);
    return select;
  };
  const source = choose({all: t('All providers', '全部来源'), ll: 'LeviLamina', pier: 'Pier',
    clientHooks: t('Pier on client', 'Pier 客户端'), bds: t('Pier on BDS only', 'Pier 仅 BDS')});
  const reply = choose({all: t('All replies', '全部回写方式'), cancel: t('Cancellable', '可取消'),
    edit: t('Edits or actions', '可改字段或动作'), observe: t('Read only', '只读')});
  const reset = document.createElement('button');
  reset.type = 'button';
  reset.textContent = t('Reset', '重置');
  const count = document.createElement('output');
  count.setAttribute('aria-live', 'polite');
  bar.append(search, source, reply, reset, count);
  root.prepend(bar);

  const groups = Array.from(root.querySelectorAll('.pier-event-group'), group => {
    const title = group.querySelector('h2').textContent;
    const rows = Array.from(group.querySelectorAll('tbody tr'), row => {
      const marker = row.querySelector('[data-reply]');
      const id = row.querySelector('code').textContent;
      const kind = marker.dataset.reply;
      const text = [title, ...Array.from(row.cells, cell => cell.textContent)].join(' ').toLowerCase();
      const provider = id.startsWith('ll::') ? 'll' : 'pier';
      const edit = kind === 'edit' || !!row.cells[2].querySelector('code');
      if (kind !== 'base' && navigator.clipboard) {
        const copy = document.createElement('button');
        copy.type = 'button';
        copy.textContent = t('Copy', '复制');
        copy.setAttribute('aria-label', t('Copy ', '复制 ') + id);
        copy.addEventListener('click', async () => {
          try {
            await navigator.clipboard.writeText(id);
            copy.textContent = t('Copied', '已复制');
          } catch {
            copy.textContent = t('Select ID manually', '请手动选中 ID');
          }
          setTimeout(() => { copy.textContent = t('Copy', '复制'); }, 1600);
        });
        row.cells[0].querySelector('code').after(copy);
      }
      return {row, text, provider, kind, edit, side: marker.dataset.side};
    });
    return {group, rows};
  });
  function filter() {
    const terms = search.value.trim().toLowerCase().split(/\s+/);
    let matches = 0;
    for (const {group, rows} of groups) {
      let visible = 0;
      for (const {row, text, provider, kind, edit, side} of rows) {
        row.hidden = !terms.every(term => text.includes(term)) ||
          (source.value === 'clientHooks' ? side !== 'both' :
            source.value !== 'all' && source.value !== provider && source.value !== side) ||
          (reply.value !== 'all' && (reply.value === 'edit' ? !edit : reply.value !== kind));
        if (!row.hidden) {
          visible++;
          if (kind !== 'base') matches++;
        }
      }
      group.hidden = !visible;
    }
    count.textContent = zh ? `${matches} 个事件` : `${matches} events`;
  }
  function clear() {
    search.value = '';
    source.value = reply.value = 'all';
    filter();
  }
  bar.addEventListener('input', filter);
  reset.addEventListener('click', () => { clear(); search.focus(); });
  window.addEventListener('hashchange', () => {
    const target = document.getElementById(location.hash.slice(1));
    if (root.contains(target) && target.closest('[hidden]')) {
      clear();
      target.scrollIntoView();
    }
  });
  filter();
})();
