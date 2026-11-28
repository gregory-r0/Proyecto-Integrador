# Sitio web RaízSmart — Proyecto de riego para rábanos

## Archivos
- `index.html`: estructura de las 11 secciones.
- `Style.css`: diseño adaptable a computadoras y celulares.
- `script.js`: navegación, panel de monitoreo y conexión MQTT preparada.

## Antes de publicar
1. Reemplazar los espacios de fotografía por imágenes reales del equipo y del prototipo.
2. Completar los nombres, responsabilidades, correo y redes sociales.
3. Añadir el enlace real de la simulación y del repositorio en `script.js`.
4. Configurar `MQTT_CONFIG.brokerUrl` y `MQTT_CONFIG.topic` en `script.js`.
5. Hacer que el ESP32 publique mensajes JSON en ese mismo tema MQTT. El formato inicial esperado es:
   `{"humedad":58,"bomba":"ENCENDIDA","techo":"CERRADO","temperatura":27}`
   Los valores anteriores son solo un ejemplo de formato, no datos reales.
6. Probar la conexión con el ESP32 físico antes de afirmar que el monitoreo funciona.

## Importante sobre MQTT
El navegador necesita un endpoint MQTT sobre WebSocket (normalmente `wss://...`), mientras que el ESP32 puede conectarse mediante MQTT TCP. Ambos deben usar el mismo broker y el mismo tema. No publiques credenciales privadas dentro de un sitio web público. Para una entrega segura y estable, se recomienda un broker y credenciales apropiados o un backend intermediario.

## Publicar
Puedes subir los tres archivos a un repositorio y desplegar la carpeta en GitHub Pages, Netlify o un servicio similar. Para GitHub Pages, configura el repositorio para publicar desde la rama principal y la carpeta raíz.
