// main.js (versión funcional sin import)

// --- Configurar Firebase desde UMD ---
const firebaseConfig = {
  apiKey: "AIzaSyBtFlRCCtZ9u-oRF_HXDYSNwFmLLE5kFpo",
  authDomain: "carreras-f1.firebaseapp.com",
  projectId: "carreras-f1",
  storageBucket: "carreras-f1.appspot.com",
  messagingSenderId: "139108659283",
  appId: "1:139108659283:web:80ec0d2ce1d988681716a6",
  databaseURL: "https://carreras-f1-default-rtdb.firebaseio.com/"
};

const app = firebase.initializeApp(firebaseConfig);
const db = firebase.database();

// --- Datos de escuderías ---
const teams = [
  { name: "Ferrari", logo: "teams/ferrari.png" },
  { name: "Mercedes", logo: "teams/mercedes.png" },
  { name: "Red Bull", logo: "teams/redbull.png" },
  { name: "McLaren", logo: "teams/mclaren.png" },
  { name: "Alpine", logo: "teams/alpine.png" },
  { name: "Aston Martin", logo: "teams/astonmartin.png" },
  { name: "Williams", logo: "teams/williams.png" },
  { name: "AlphaTauri", logo: "teams/alphatauri.png" }
];

let piloto1Listo = false;
let piloto2Listo = false;

function createGrid(containerId) {
  const container = document.getElementById(containerId);
  if (!container) return;
  teams.forEach(team => {
    const div = document.createElement("div");
    div.classList.add("team-card");
    div.dataset.nombre = team.name;

    const img = document.createElement("img");
    img.src = team.logo;
    img.alt = team.name;

    div.appendChild(img);
    div.onclick = () => {
      container.querySelectorAll(".team-card").forEach(c => c.classList.remove("selected"));
      div.classList.add("selected");
    };

    container.appendChild(div);
  });
}

function validarPiloto(apellidoId, gridId, btnId, setReadyFlag) {
  const apellido = document.getElementById(apellidoId).value.trim();
  const numero = document.getElementById(apellidoId + "-num").value.trim();
  const selected = document.querySelector(`#${gridId} .selected`);
  const btn = document.getElementById(btnId);
  if (apellido !== "" && numero !== "" && selected) {
    btn.classList.add("ready");
    btn.disabled = true;
    setReadyFlag(true);
    verificarAmbosListos();
  } else {
    alert("Por favor, escriba su apellido, número y seleccione una escudería.");
  }
}

function verificarAmbosListos() {
  if (piloto1Listo && piloto2Listo) {
    const barra = document.getElementById("loadingBar");
    barra.classList.remove("d-none");
    setTimeout(() => {
      window.location.href = "carrera.html";
    }, 2000);
  }
}

function guardarPiloto(pilotoId) {
  const apellido = document.getElementById(`apellido${pilotoId}`).value;
  const numero = parseInt(document.getElementById(`apellido${pilotoId}-num`).value);
  const selected = document.querySelector(`#teams${pilotoId} .selected`);
  const escuderia = selected ? selected.dataset.nombre : "F1";
  const codigo = apellido.substring(0, 3).toUpperCase();

  if (!apellido || isNaN(numero)) {
    alert(`Por favor completa los datos del Piloto ${pilotoId}`);
    return;
  }

  const piloto = {
    apellido,
    numero,
    escuderia,
    codigo,
    estado: "listo"
  };

  const refPiloto = db.ref(`carrera_actual/pilotos/piloto${pilotoId}`);
  refPiloto.set(piloto)
    .then(() => {
      console.log(`Piloto ${pilotoId} guardado correctamente`);
    })
    .catch((error) => {
      console.error(`Error al guardar piloto ${pilotoId}:`, error);
    });
}

window.addEventListener("DOMContentLoaded", () => {
  createGrid("teams1");
  createGrid("teams2");

  document.getElementById("btn1").addEventListener("click", () => {
    guardarPiloto(1);
    validarPiloto("apellido1", "teams1", "btn1", val => piloto1Listo = val);
  });

  document.getElementById("btn2").addEventListener("click", () => {
    guardarPiloto(2);
    validarPiloto("apellido2", "teams2", "btn2", val => piloto2Listo = val);
  });
});
