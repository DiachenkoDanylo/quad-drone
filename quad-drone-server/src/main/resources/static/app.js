const ahiC = document.getElementById('ahi');
const thrC = document.getElementById('thr');
const ac = ahiC.getContext('2d');
const tc = thrC.getContext('2d');

const W = 200, H = 200, CX = W/2, CY = H/2, R = 88;

const stateApp = state;//{ rx: 0, ry: 0, ly: 0 };

function isDark() {
  return window.matchMedia('(prefers-color-scheme: dark)').matches ||
    document.documentElement.getAttribute('data-mode') === 'dark';
}

function drawAHI() {
  const dark = isDark();
  const roll = (stateApp.rx / 50) * 45;
  const pitch = (stateApp.ry / 50) * 30;

  ac.clearRect(0, 0, W, H);

  ac.save();
  ac.beginPath();
  ac.arc(CX, CY, R, 0, Math.PI*2);
  ac.clip();

  ac.save();
  ac.translate(CX, CY);
  ac.rotate(roll * Math.PI / 180);

  const pitchPx = pitch * 2.8;
  const horizonY = pitchPx;

  const skyH = R * 2 + 40;
  const grd = ac.createLinearGradient(0, -skyH/2 + horizonY, 0, horizonY);
  grd.addColorStop(0, dark ? '#0a2a4a' : '#2196f3');
  grd.addColorStop(1, dark ? '#1a5080' : '#64b5f6');
  ac.fillStyle = grd;
  ac.fillRect(-R-10, -R-10 + horizonY, (R+10)*2, R*2+10);

  const gndGrd = ac.createLinearGradient(0, horizonY, 0, R+10 + horizonY);
  gndGrd.addColorStop(0, dark ? '#3b2000' : '#8d6e63');
  gndGrd.addColorStop(1, dark ? '#1a0e00' : '#5d4037');
  ac.fillStyle = gndGrd;
  ac.fillRect(-R-10, horizonY, (R+10)*2, R*2+10);

  ac.strokeStyle = dark ? '#ffffff88' : '#00000033';
  ac.lineWidth = 0.5;
  for (let deg = -60; deg <= 60; deg += 10) {
    if (deg === 0) continue;
    const py = -deg * 2.8 + horizonY;
    const len = deg % 20 === 0 ? 28 : 14;
    ac.beginPath();
    ac.moveTo(-len, py);
    ac.lineTo(len, py);
    ac.stroke();
  }

  ac.strokeStyle = '#ffffff';
  ac.lineWidth = 2;
  ac.beginPath();
  ac.moveTo(-40, horizonY);
  ac.lineTo(40, horizonY);
  ac.stroke();

  ac.restore();

  ac.strokeStyle = dark ? '#ffffffcc' : '#000000aa';
  ac.lineWidth = 1;
  for (let deg = -60; deg <= 60; deg += 30) {
    if (deg === 0) continue;
    const ang = (deg - 90) * Math.PI / 180;
    const ix = CX + R * Math.cos(ang);
    const iy = CY + R * Math.sin(ang);
    const ox = CX + (R-8) * Math.cos(ang);
    const oy = CY + (R-8) * Math.sin(ang);
    ac.beginPath();
    ac.moveTo(ix, iy);
    ac.lineTo(ox, oy);
    ac.stroke();
  }

  const triAng = (-90 - roll) * Math.PI / 180;
  const tx = CX + R * Math.cos(triAng);
  const ty = CY + R * Math.sin(triAng);
  ac.fillStyle = dark ? '#fbbf24' : '#f59e0b';
  ac.beginPath();
  ac.save();
  ac.translate(tx, ty);
  ac.rotate(triAng + Math.PI/2);
  ac.moveTo(0, -6);
  ac.lineTo(4, 3);
  ac.lineTo(-4, 3);
  ac.closePath();
  ac.fill();
  ac.restore();

  ac.strokeStyle = dark ? '#fbbf24' : '#f59e0b';
  ac.lineWidth = 2.5;
  ac.lineCap = 'round';
  ac.beginPath();
  ac.moveTo(CX - 38, CY);
  ac.lineTo(CX - 18, CY);
  ac.moveTo(CX - 18, CY);
  ac.lineTo(CX - 18, CY + 8);
  ac.stroke();
  ac.beginPath();
  ac.moveTo(CX + 38, CY);
  ac.lineTo(CX + 18, CY);
  ac.moveTo(CX + 18, CY);
  ac.lineTo(CX + 18, CY + 8);
  ac.stroke();
  ac.beginPath();
  ac.arc(CX, CY, 4, 0, Math.PI*2);
  ac.strokeStyle = dark ? '#fbbf24' : '#f59e0b';
  ac.lineWidth = 2;
  ac.stroke();

  ac.restore();

  ac.beginPath();
  ac.arc(CX, CY, R, 0, Math.PI*2);
  ac.strokeStyle = dark ? '#ffffff44' : '#00000033';
  ac.lineWidth = 2;
  ac.stroke();

  const rollDeg = Math.round(roll);
  const pitchDeg = Math.round(-pitch);
  ac.fillStyle = dark ? '#fbbf24cc' : '#000000aa';
  ac.font = '11px monospace';
  ac.textAlign = 'center';
  ac.fillText(`R ${rollDeg > 0 ? '+' : ''}${rollDeg}°  P ${pitchDeg > 0 ? '+' : ''}${pitchDeg}°`, CX, CY + R + 14);
}

function drawThrottle() {
  const dark = isDark();
  const TW = 48, TH = 160;
  tc.clearRect(0, 0, TW, TH);

  const norm = (stateApp.ly + 50) / 100;

  tc.fillStyle = dark ? '#1f2937' : '#e5e7eb';
  tc.beginPath();
  tc.roundRect(10, 8, 28, TH-16, 4);
  tc.fill();

  const barH = norm * (TH - 16);
  const barY = TH - 8 - barH;

  const grd = tc.createLinearGradient(0, barY, 0, TH-8);
  grd.addColorStop(0, '#10b981');
  grd.addColorStop(0.6, '#f59e0b');
  grd.addColorStop(1, '#ef4444');

  const tempGrd = tc.createLinearGradient(0, 8, 0, TH-8);
  tempGrd.addColorStop(0, '#ef4444');
  tempGrd.addColorStop(0.4, '#f59e0b');
  tempGrd.addColorStop(1, '#10b981');

  tc.fillStyle = tempGrd;
  tc.save();
  tc.beginPath();
  tc.roundRect(10, 8, 28, TH-16, 4);
  tc.clip();
  tc.fillRect(10, barY, 28, barH);
  tc.restore();

  const pct = Math.round(norm * 100);
  tc.fillStyle = dark ? '#fbbf24' : '#374151';
  tc.font = '10px monospace';
  tc.textAlign = 'center';
  tc.fillText(`${pct}%`, TW/2, TH - 2);

  tc.strokeStyle = dark ? '#ffffff44' : '#00000033';
  tc.lineWidth = 0.5;
  for (let i = 1; i < 4; i++) {
    const y = 8 + (TH-16) * i / 4;
    tc.beginPath();
    tc.moveTo(10, y);
    tc.lineTo(38, y);
    tc.stroke();
  }
}

function tick() {
  drawAHI();
  drawThrottle();
  requestAnimationFrame(tick);
}

tick();
