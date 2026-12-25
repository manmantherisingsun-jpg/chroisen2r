/* The player's APK, kept in IndexedDB as plain bytes (Safari's private windows refuse to store a Blob). Saves are not
   here: the engine's own folder is (app.mjs). */
const NAME = 'chroisen2r-game'
const STORE = 'files'

function open() {
  return new Promise((done, fail) => {
    const request = indexedDB.open(NAME, 1)
    request.onupgradeneeded = () => request.result.createObjectStore(STORE)
    request.onsuccess = () => done(request.result)
    request.onerror = () => fail(request.error)
  })
}

async function run(mode, work) {
  const database = await open()
  try {
    return await new Promise((done, fail) => {
      const transaction = database.transaction(STORE, mode)
      const request = work(transaction.objectStore(STORE))
      transaction.oncomplete = () => done(request.result)
      transaction.onabort = () => fail(transaction.error ?? new Error('Storage was refused'))
    })
  } finally {
    database.close()
  }
}

export const hasApk = async () => (await run('readonly', (store) => store.count('apk'))) > 0
/** The APK's ArrayBuffer. */
export const readApk = () => run('readonly', (store) => store.get('apk'))
export const writeApk = (bytes) => run('readwrite', (store) => store.put(bytes, 'apk'))
export const removeApk = () => run('readwrite', (store) => store.delete('apk'))
