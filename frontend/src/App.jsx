import { useState } from 'react';
import StartPage from './components/StartPage';
import Dashboard from './components/Dashboard';

function App() {
  const [data, setData] = useState(null);

  if (data) {
    return <Dashboard data={data} setData={setData} onReset={() => setData(null)} />;
  }

  return <StartPage onDataReady={setData} />;
}

export default App;
