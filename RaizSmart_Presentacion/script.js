let diapositivaActual = 0;

const diapositivas = document.querySelectorAll(".diapositiva");
const botonesNav = document.querySelectorAll(".nav-links button");
const contador = document.getElementById("contador");
const botonAnterior = document.getElementById("anterior");
const botonSiguiente = document.getElementById("siguiente");

function mostrarDiapositiva(numero) {
  diapositivas[diapositivaActual].classList.remove("activa");
  if (botonesNav[diapositivaActual]) {
    botonesNav[diapositivaActual].classList.remove("activa-nav");
  }

  diapositivaActual = numero;

  diapositivas[diapositivaActual].classList.add("activa");
  if (botonesNav[diapositivaActual]) {
    botonesNav[diapositivaActual].classList.add("activa-nav");
  }

  contador.textContent =
    (diapositivaActual + 1) + " / " + diapositivas.length;

  botonAnterior.disabled = diapositivaActual === 0;
  botonSiguiente.disabled =
    diapositivaActual === diapositivas.length - 1;
}

function cambiarDiapositiva(direccion) {
  let nueva = diapositivaActual + direccion;

  if (nueva >= 0 && nueva < diapositivas.length) {
    mostrarDiapositiva(nueva);
  }
}

function irDiapositiva(numero) {
  if (numero >= 0 && numero < diapositivas.length) {
    mostrarDiapositiva(numero);
  }
}

document.addEventListener("keydown", function(event) {
  if (event.key === "ArrowRight") {
    cambiarDiapositiva(1);
  }

  if (event.key === "ArrowLeft") {
    cambiarDiapositiva(-1);
  }
});

mostrarDiapositiva(0);