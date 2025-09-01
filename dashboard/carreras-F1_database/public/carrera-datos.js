// Configurar Firebase v8
const firebaseConfig = {
  apiKey: "AIzaSyBtFlRCCtZ9u-oRF_HXDYSNwFmLLE5kFpo",
  authDomain: "carreras-f1.firebaseapp.com",
  projectId: "carreras-f1",
  storageBucket: "carreras-f1.appspot.com",
  messagingSenderId: "139108659283",
  appId: "1:139108659283:web:80ec0d2ce1d988681716a6",
  databaseURL: "https://carreras-f1-default-rtdb.firebaseio.com/"
};

firebase.initializeApp(firebaseConfig);
const db = firebase.database();

// Leer datos de los pilotos
function actualizarTarjetasPilotos() {
  db.ref("carrera_actual/pilotos").once("value").then(snapshot => {
    const data = snapshot.val();
    if (!data) return;

    const piloto1 = data.piloto1;
    const piloto2 = data.piloto2;

    if (piloto1) actualizarTarjeta("1", piloto1);
    if (piloto2) actualizarTarjeta("2", piloto2);
  });
}

function actualizarTablaPilotos() {
  db.ref("carrera_actual/pilotos").once("value").then(snapshot => {
    const data = snapshot.val();
    if (!data) return;

    const piloto1 = data.piloto1;
    const piloto2 = data.piloto2;

    const celdaP1 = document.getElementById("p1-codigo");
    const celdaP2 = document.getElementById("p2-codigo");
    if (celdaP1) celdaP1.textContent = `${piloto1.codigo} | #${piloto1.numero}`;
    if (celdaP2) celdaP2.textContent = `${piloto2.codigo} | #${piloto2.numero}`;
  });
}

function actualizarTarjeta(num, piloto) {
  document.querySelector(`#piloto${num}-equipo`).textContent = piloto.escuderia;
  document.querySelector(`#piloto${num}-nombre`).textContent = piloto.apellido;
  document.querySelector(`#piloto${num}-codigo`).textContent = piloto.codigo;
  document.querySelector(`#piloto${num}-numero`).textContent = "#" + piloto.numero;
  document.querySelector(`#piloto${num}-logo`).src = `teams/${piloto.escuderia.toLowerCase().replace(/ /g, '')}.png`;
  const tarjeta = document.querySelector(`#piloto${num}-card`);
  tarjeta.classList.remove(...tarjeta.classList);
  tarjeta.classList.add("driver-card", `team-${piloto.escuderia.toLowerCase().replace(/ /g, '')}`);
}

function escucharSectores(pilotoKey, filaIndex) {
  db.ref("carrera_actual/vueltas").on("value", snapshot => {
    const vueltas = snapshot.val();
    if (!vueltas) return;

    let ultimaVuelta = 0;
    let data = null;

    for (const key in vueltas) {
      if (!isNaN(parseInt(key)) && vueltas[key][pilotoKey]) {
        ultimaVuelta = key;
        data = vueltas[key][pilotoKey];
      }
    }

    if (!data) return;

    if (pilotoKey === "Piloto1") {
      document.getElementById("p1-vuelta").textContent = ultimaVuelta;
      document.getElementById("p1-s1").textContent = data.sector1 ?? "-";
      document.getElementById("p1-s2").textContent = data.sector2 ?? "-";
      document.getElementById("p1-s3").textContent = data.sector3 ?? "-";
      document.getElementById("p1-total").textContent = data.total ? data.total + "s" : "0.000s";
    } else if (pilotoKey === "Piloto2") {
      document.getElementById("p2-vuelta").textContent = ultimaVuelta;
      document.getElementById("p2-s1").textContent = data.sector1 ?? "-";
      document.getElementById("p2-s2").textContent = data.sector2 ?? "-";
      document.getElementById("p2-s3").textContent = data.sector3 ?? "-";
      document.getElementById("p2-total").textContent = data.total ? data.total + "s" : "0.000s";
    }
  });
}

function monitorearSensores() {
  const controles = ["control1", "control2"];
  const pilotoMap = {
    "control1": "Piloto1",
    "control2": "Piloto2"
  };

  const timestamps = {
    "Piloto1": [],
    "Piloto2": []
  };

  controles.forEach(control => {
    db.ref(`controles/${control}/sensor`).on("value", async snapshot => {
      const valor = snapshot.val();
      const piloto = pilotoMap[control];
      if (valor !== 1) return;

      const now = new Date();
      const hora = now.getHours().toString().padStart(2, "0");
      const minutos = now.getMinutes().toString().padStart(2, "0");
      const segundos = now.getSeconds().toString().padStart(2, "0");
      const actual = `${hora}:${minutos}:${segundos}`;

      const inicioSnap = await db.ref("carrera_actual/inicio").once("value");
      const inicio = inicioSnap.val();
      if (!inicio) return;

      const tActual = new Date(`1970-01-01T${actual}Z`).getTime();
      const tInicio = new Date(`1970-01-01T${inicio}Z`).getTime();
      const diferencia = Math.floor((tActual - tInicio) / 1000); // en segundos

      const ts = timestamps[piloto];
      ts.push(diferencia);

      const pilotoDbKey = piloto === "Piloto1" ? "piloto1" : "piloto2";
      const vueltasCompletadasSnap = await db.ref(`carrera_actual/pilotos/${pilotoDbKey}/vueltasCompletas`).once("value");
      let vueltasCompletadas = vueltasCompletadasSnap.val() || 0;

      const vueltasTotalesSnap = await db.ref("carrera_actual/vueltasTotales").once("value");
      const vueltasTotales = vueltasTotalesSnap.val();

      if (vueltasCompletadas >= vueltasTotales) {
        console.log(`${piloto} ya completó la carrera.`);
        return;
          }

          const vueltaIndex = vueltasCompletadas + 1;
          const sectorKey = "sector" + ts.length;

          if (ts.length === 3) {
            const sector1 = ts[0];
            const sector2 = ts[1] - ts[0];
            const sector3 = ts[2] - ts[1];
            const total = sector1 + sector2 + sector3;

            await db.ref(`carrera_actual/vueltas/${vueltaIndex}/${piloto}`).update({
              sector1: sector1,
              sector2: sector2,
              sector3: sector3,
              total: total
            });

            timestamps[piloto] = [];

            await db.ref(`carrera_actual/pilotos/${pilotoDbKey}/vueltasCompletas`).set(vueltasCompletadas + 1);

            if (vueltasCompletadas + 1 === vueltasTotales) {
      let tiempoTotalCarrera = 0;

      for (let i = 1; i <= vueltasTotales; i++) {
        const vueltaSnap = await db.ref(`carrera_actual/vueltas/${i}/${piloto}`).once("value");
        const datos = vueltaSnap.val();
        if (datos && typeof datos.total === "number") {
          tiempoTotalCarrera += datos.total;
        }
      }

      await db.ref(`carrera_actual/pilotos/${pilotoDbKey}/tiempo_carrera`).set(tiempoTotalCarrera);
      console.log(`✅ ${piloto} terminó la carrera con tiempo total acumulado: ${tiempoTotalCarrera}s`);
    }

      }else {
        await db.ref(`carrera_actual/vueltas/${vueltaIndex}/${piloto}`).update({
          [sectorKey]: ts[ts.length - 1] - (ts[ts.length - 2] || 0)
        });
      }

      const piloto1TiempoSnap = await db.ref("carrera_actual/pilotos/piloto1/tiempo_carrera").once("value");
      const piloto2TiempoSnap = await db.ref("carrera_actual/pilotos/piloto2/tiempo_carrera").once("value");

      if (piloto1TiempoSnap.exists() && piloto2TiempoSnap.exists()) {
        console.log("🏁 Ambos pilotos finalizaron. Redirigiendo a winner.html");
        setTimeout(() => {
          window.location.href = "winner.html";
        }, 3000);
      }
    });
  });
}

function actualizarTablaVueltas() {
  const tablaBody = document.getElementById("lapTableBody");

  db.ref("carrera_actual/vueltas").on("value", snapshot => {
    const vueltas = snapshot.val();
    if (!vueltas || !tablaBody) return;

    tablaBody.innerHTML = ""; // Limpiar antes de actualizar

    const vueltasTotales = Object.keys(vueltas)
      .filter(key => !isNaN(parseInt(key)))
      .map(Number)
      .sort((a, b) => a - b);

    vueltasTotales.forEach(numVuelta => {
      const datos = vueltas[numVuelta] || {};
      const tiempoP1 = datos.Piloto1?.total ?? "-";
      const tiempoP2 = datos.Piloto2?.total ?? "-";

      const fila = document.createElement("tr");
      fila.innerHTML = `
        <td>${numVuelta}</td>
        <td>${tiempoP1}</td>
        <td>${tiempoP2}</td>
      `;
      tablaBody.appendChild(fila);
    });
  });
}


window.addEventListener("DOMContentLoaded", () => {
  actualizarTarjetasPilotos();
  actualizarTablaPilotos();
  actualizarTablaVueltas();
  escucharSectores("Piloto1", 0);
  escucharSectores("Piloto2", 1);
  monitorearSensores();
});
