# GP2040-CE Web Configurator

Simple web application for gamepad configuration.

## Requirements

* NodeJS and NPM to build the React app. The mock data server needs NodeJS 22.12 or newer.

## Development

### Mocked board

Run `npm run dev`. This will start up the React app and a [Hono](https://hono.dev) server for mock data during development, allowing testing of the configurator without loading it onto the MCU, which is a SLOW process.

The mock data server is running at <http://localhost:8080>. It also serves:

* <http://localhost:8080/schema>: the OpenAPI spec of the web config API
* <http://localhost:8080/docs>: the same spec in [RapiDoc](https://rapidocweb.com)

The schemas are in `www/server/schemas.ts`. Requests that do not match their schema are logged as a warning and still answered, because the firmware accepts them too.

### Connected board

Run `npm run dev-board`. This will start up the React app and try connect to the board running the
[web-configurator](https://gp2040-ce.info/web-configurator).

### API Endpoints

When adding a new API endpoint to the GP2040-CE Configurator:

> NOTE: All endpoints should be under the `/api` path

* Add the endpoint to `src/webconfig.cpp`.
  * Use the naming convention `/api/{[get/set]EndpointPath}` for the path
  * Create the backing function with the same name as the API path: `std::string getNewEndpoint()`, or `DataAndStatusCode setNewEndpoint()` if it can refuse a request
  * Add it with its path to `handlerFuncs`, or to `handlerFuncsWithStatusCode` if it returns a `DataAndStatusCode`
* Describe its JSON as a message in `proto/webapi.proto`. In C++, fill the generated struct and set `has_xxx = true` for each optional field (without it the field is left out of the JSON) and convert it with `WebApi::toJSON` and `WebApi::fromJSON`. See `getLedOptions` and `setLedOptions`.
* Add its schema to `www/server/schemas.ts`, ending with `satisfies z.ZodType<webapi.YourMessage>` so that the editor compares it with the message. A nested message needs its own schema and `satisfies`, or its fields are not compared.
* Add a mock data endpoint to `www/server/app.ts`
* Add the client-side API function to `www/src/Services/WebApi.js`.
* If a form edits it, add the form's rules to `www/src/Schemas`, with the helpers in `www/src/Services/FormSchema.ts`.

### Files

Use JPG and PNG files for images, SVG file support requires modification to the lwIP library that hasn't been completed.

## Building

If you just want to rebuild the React app in production mode for some reason, you can run `npm run build` from the `www` folder.

The `makefsdata.js` script is used to build the React application and regenerate the embedded data in `lib/httpd/fsdata.c`. The `makefsdata` tool that performs the conversion doesn't set the correct `#include` lines for our use. This script will fix this issue.

Precompiled binaries of `makefsdata` for Windows, Linux and macOS are included in the `tools` folder.

## Bundle size

After adding any type of dependency please check the production bundle size either by running `npm run build` or a more detailed breakdown `npm run analyze`

## References

Original example:

* <https://forums.raspberrypi.com/viewtopic.php?t=306888>
* <https://github.com/maxnet/pico-webserver>

Convert text to bytes:

* <https://onlineasciitools.com/convert-ascii-to-bytes>
* <https://onlineasciitools.com/convert-bytes-to-ascii>

Create image map:

* <https://www.image-map.net/>
