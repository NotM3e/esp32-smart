import { useState, useEffect } from 'react'

const ESP = 'http://10.47.163.122'

export default function App() {
  const [on, setOn] = useState(null)
  const [error, setError] = useState('')

  useEffect(() => {
    fetch(`${ESP}/api/status`)
      .then(r => r.json())
      .then(d => setOn(d.on))
      .catch(() => setError('Brak połączenia z płytką'))
  }, [])

  function toggle() {
    fetch(`${ESP}/api/toggle`, { method: 'POST' })
      .then(r => r.json())
      .then(d => setOn(d.on))
      .catch(() => setError('Brak połączenia z płytką'))
  }

  return (
    <div>
      <h1>Smart Home</h1>
      {error && <p style={{ color: 'red' }}>{error}</p>}
      <p>Żarówka: {on === null ? '...' : on ? 'włączona' : 'wyłączona'}</p>
      <button onClick={toggle}>Przełącz</button>
    </div>
  )
}