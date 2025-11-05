# E-commerce API Documentation

## Overview
A comprehensive e-commerce platform API that provides user management, product catalog, inventory tracking, and order processing capabilities with advanced filtering, search, and analytics features.

## Base URL
```
https://api.ecommerce.com/api/v1
```

## Authentication

### Security Schemes
- **Bearer Authentication**: JWT tokens for user authentication
- **API Key Authentication**: X-API-Key header for service-to-service communication

### Required Scopes
- **Customer**: Basic shopping and order management
- **Merchant**: Product and inventory management
- **Admin**: Full platform access
- **Moderator**: Content moderation capabilities

## Data Models

### User Object
| Field | Type | Required | Description | Example |
|-------|------|----------|-------------|---------|
| `id` | string | No | Auto-generated user ID | `usr_64f1a2b3c4d5e6f7` |
| `email` | string (email) | Yes | User's email address | `john.doe@example.com` |
| `firstName` | string | Yes | User's first name | `John` |
| `lastName` | string | Yes | User's last name | `Doe` |
| `role` | enum | Yes | User role: `customer`, `admin`, `merchant`, `moderator` | `customer` |
| `profile` | object | No | User profile information | See UserProfile schema |
| `addresses` | array | No | User addresses | Array of Address objects |
| `status` | enum | No | `active`, `inactive`, `suspended`, `pending_verification` | `active` |
| `preferences` | object | No | User preferences | See UserPreferences schema |
| `createdAt` | datetime | No | Account creation timestamp | `2024-01-15T10:30:00Z` |
| `lastLoginAt` | datetime | No | Last login timestamp | `2024-01-20T09:15:00Z` |

### UserProfile Object
| Field | Type | Description |
|-------|------|-------------|
| `avatar` | string (uri) | URL to user's profile picture |
| `phone` | string | User's phone number (regex: `^[\+]?[1-9][\d]{0,15}$`) |
| `dateOfBirth` | date | User's date of birth |
| `gender` | enum | `male`, `female`, `other`, `prefer_not_to_say` |
| `bio` | string | User's biography (max 500 characters) |
| `socialLinks` | object | Social media links (twitter, linkedin, instagram) |

### Address Object
| Field | Type | Required | Description |
|-------|------|----------|-------------|
| `id` | string | No | Address ID |
| `type` | enum | No | `billing`, `shipping`, `both` |
| `label` | string | No | Address label (e.g., "Home", "Work") |
| `street` | string | Yes | Street address |
| `city` | string | Yes | City name |
| `state` | string | No | State or province |
| `country` | string | Yes | Country code (ISO 3166-1 alpha-2) |
| `postalCode` | string | Yes | Postal or ZIP code |
| `isDefault` | boolean | No | Whether this is the default address |

### UserPreferences Object
| Field | Type | Default | Description |
|-------|------|---------|-------------|
| `language` | enum | `en` | Preferred language: `en`, `es`, `fr`, `de`, `it`, `pt`, `ja`, `zh` |
| `currency` | enum | `USD` | Preferred currency: `USD`, `EUR`, `GBP`, `JPY`, `CAD`, `AUD` |
| `timezone` | string | - | User's timezone (e.g., "America/New_York") |
| `notifications` | object | - | Notification preferences (email, sms, push, marketing) |
| `privacySettings` | object | - | Privacy settings (profileVisibility, showOnlineStatus, allowDataCollection) |

### Product Object
| Field | Type | Required | Description |
|-------|------|----------|-------------|
| `id` | string | No | Product ID |
| `name` | string | Yes | Product name |
| `description` | string | Yes | Product description |
| `price` | decimal | Yes | Product price (minimum: 0) |
| `discountPrice` | decimal | No | Discounted price if applicable |
| `currency` | enum | No | Currency: `USD`, `EUR`, `GBP`, `JPY`, `CAD`, `AUD` |
| `merchantId` | string | Yes | ID of the merchant selling the product |
| `categoryId` | string | Yes | Product category ID |
| `tags` | array | No | Product tags for search and filtering |
| `images` | array | No | Product image URLs |
| `inventory` | object | No | Product inventory details |
| `specifications` | object | No | Product specifications (flexible structure) |
| `status` | enum | No | `active`, `inactive`, `out_of_stock`, `discontinued` |
| `rating` | object | No | Average rating and count |
| `seoData` | object | No | SEO metadata (metaTitle, metaDescription, slug) |
| `createdAt` | datetime | No | Creation timestamp |
| `updatedAt` | datetime | No | Last update timestamp |

### ProductInventory Object
| Field | Type | Description |
|-------|------|-------------|
| `quantity` | integer | Available quantity (minimum: 0) |
| `reserved` | integer | Reserved quantity in carts/pending orders |
| `threshold` | integer | Low stock threshold |
| `trackingEnabled` | boolean | Whether to track inventory |
| `variants` | array | Product variants with individual inventory |

### Order Object
| Field | Type | Required | Description |
|-------|------|----------|-------------|
| `id` | string | No | Order ID |
| `orderNumber` | string | No | Human-readable order number |
| `customerId` | string | Yes | Customer's user ID |
| `items` | array | Yes | Array of OrderItem objects |
| `status` | enum | No | `pending`, `confirmed`, `processing`, `shipped`, `delivered`, `cancelled`, `refunded` |
| `totals` | object | No | Order totals breakdown |
| `shippingAddress` | object | Yes | Shipping address |
| `billingAddress` | object | No | Billing address |
| `paymentMethod` | object | Yes | Payment method details |
| `shipping` | object | No | Shipping information |
| `notes` | string | No | Order notes or special instructions |
| `estimatedDelivery` | datetime | No | Estimated delivery date |
| `actualDelivery` | datetime | No | Actual delivery date |
| `createdAt` | datetime | No | Order creation timestamp |
| `updatedAt` | datetime | No | Last update timestamp |

## API Endpoints

---

## Users Management

### GET /api/v1/users
**Summary**: Get all users with advanced filtering

**Authentication**: Bearer Token Required

**Query Parameters**:
| Parameter | Type | Default | Description |
|-----------|------|---------|-------------|
| `page` | integer | 1 | Page number for pagination |
| `limit` | integer | 20 | Number of users per page (max 100) |
| `role` | array | - | Filter by user roles |
| `status` | string | - | Filter by user status |
| `search` | string | - | Search in name, email, or phone |
| `createdAfter` | datetime | - | Filter users created after this date |
| `createdBefore` | datetime | - | Filter users created before this date |
| `sortBy` | enum | createdAt | Sort field: `createdAt`, `lastLoginAt`, `firstName`, `email` |
| `sortOrder` | enum | desc | Sort order: `asc`, `desc` |
| `include` | array | - | Include related data: `profile`, `addresses`, `preferences` |

**Example Request**:
```http
GET /api/v1/users?role=customer&status=active&page=1&limit=20&sortBy=createdAt&include=profile,addresses HTTP/1.1
Host: api.ecommerce.com
Authorization: Bearer eyJhbGciOiJIUzI1NiIsInR5cCI6IkpXVCJ9...
Accept: application/json
```

**Response (200 OK)**:
```json
{
  "data": [
    {
      "id": "usr_64f1a2b3c4d5e6f7",
      "email": "john.doe@example.com",
      "firstName": "John",
      "lastName": "Doe",
      "role": "customer",
      "status": "active",
      "profile": {
        "avatar": "https://api.ecommerce.com/avatars/usr_64f1a2b3c4d5e6f7.jpg",
        "phone": "+1234567890",
        "bio": "Frequent online shopper"
      },
      "addresses": [
        {
          "id": "addr_123",
          "type": "both",
          "label": "Home",
          "street": "123 Main St",
          "city": "New York",
          "state": "NY",
          "country": "US",
          "postalCode": "10001",
          "isDefault": true
        }
      ],
      "createdAt": "2024-01-15T10:30:00Z",
      "lastLoginAt": "2024-01-20T09:15:00Z"
    }
  ],
  "pagination": {
    "page": 1,
    "limit": 20,
    "total": 1247,
    "totalPages": 63,
    "hasNext": true,
    "hasPrevious": false
  },
  "filters": {
    "role": ["customer"],
    "status": "active"
  },
  "sorting": {
    "field": "createdAt",
    "direction": "desc"
  }
}
```

**Error Responses**:
- **401 Unauthorized**: Invalid or missing authentication token
- **403 Forbidden**: Insufficient permissions
- **422 Validation Error**: Invalid query parameters

---

### POST /api/v1/users
**Summary**: Create a new user account

**Authentication**: Bearer Token Required

**Request Body**:
```json
{
  "email": "jane.smith@example.com",
  "firstName": "Jane",
  "lastName": "Smith",
  "password": "SecurePass123!",
  "role": "customer",
  "profile": {
    "phone": "+1987654321",
    "dateOfBirth": "1990-05-15",
    "gender": "female"
  },
  "addresses": [
    {
      "type": "shipping",
      "label": "Home",
      "street": "456 Oak Ave",
      "city": "Los Angeles",
      "state": "CA",
      "country": "US",
      "postalCode": "90210",
      "isDefault": true
    }
  ],
  "preferences": {
    "language": "en",
    "currency": "USD",
    "notifications": {
      "email": true,
      "sms": false,
      "marketing": false
    }
  },
  "sendWelcomeEmail": true
}
```

**Response (201 Created)**:
```json
{
  "id": "usr_65f2b3c4d5e6f7g8",
  "email": "jane.smith@example.com",
  "firstName": "Jane",
  "lastName": "Smith",
  "role": "customer",
  "status": "pending_verification",
  "createdAt": "2024-01-22T11:30:00Z"
}
```

**Error Responses**:
- **400 Bad Request**: Invalid input data
- **409 Conflict**: Email already exists
- **422 Validation Error**: Password doesn't meet requirements

---

### GET /api/v1/users/{userId}
**Summary**: Get user by ID with optional data inclusion

**Parameters**:
- `userId` (path, required): User ID
- `include` (query, optional): Related data to include

**Example Request**:
```bash
curl -X GET "https://api.ecommerce.com/api/v1/users/usr_64f1a2b3c4d5e6f7?include=profile,addresses,preferences" \
  -H "Authorization: Bearer your_token" \
  -H "Accept: application/json"
```

**Response (200 OK)**: Returns complete User object with included data

---

### PUT /api/v1/users/{userId}
**Summary**: Update user information

**Request Body** (partial updates allowed):
```json
{
  "firstName": "John Updated",
  "profile": {
    "bio": "Updated biography",
    "phone": "+1234567891"
  },
  "preferences": {
    "language": "es",
    "notifications": {
      "marketing": true
    }
  }
}
```

---

### DELETE /api/v1/users/{userId}
**Summary**: Delete user account (soft delete by default)

**Query Parameters**:
- `hardDelete` (boolean, default: false): Permanently delete user data (admin only)

---

## Products Management

### GET /api/v1/products
**Summary**: Search and filter products with advanced options

**Query Parameters**:
| Parameter | Type | Description |
|-----------|------|-------------|
| `page` | integer | Page number (default: 1) |
| `limit` | integer | Items per page (max: 100, default: 20) |
| `search` | string | Search in product name, description, and tags |
| `categoryId` | array | Filter by category IDs |
| `merchantId` | string | Filter by merchant |
| `status` | enum | Filter by status: `active`, `inactive`, `out_of_stock`, `discontinued` |
| `priceMin` | decimal | Minimum price filter |
| `priceMax` | decimal | Maximum price filter |
| `rating` | float | Minimum rating filter (0-5) |
| `tags` | array | Filter by product tags |
| `sortBy` | enum | Sort by: `price`, `rating`, `createdAt`, `name`, `popularity` |
| `sortOrder` | enum | Sort order: `asc`, `desc` |
| `include` | array | Include: `inventory`, `variants`, `merchant`, `category`, `reviews` |

**Example Request**:
```bash
curl -X GET "https://api.ecommerce.com/api/v1/products?search=laptop&categoryId=electronics&priceMin=500&priceMax=2000&rating=4&sortBy=price&sortOrder=asc&include=inventory,reviews" \
  -H "Accept: application/json"
```

**Response (200 OK)**:
```json
{
  "data": [
    {
      "id": "prod_123456789",
      "name": "Gaming Laptop Pro X1",
      "description": "High-performance gaming laptop with RTX 4080",
      "price": 1899.99,
      "discountPrice": 1699.99,
      "currency": "USD",
      "merchantId": "merchant_abc123",
      "categoryId": "cat_electronics_laptops",
      "tags": ["gaming", "laptop", "rtx4080", "high-performance"],
      "images": [
        "https://api.ecommerce.com/images/prod_123456789_1.jpg",
        "https://api.ecommerce.com/images/prod_123456789_2.jpg"
      ],
      "inventory": {
        "quantity": 15,
        "reserved": 3,
        "threshold": 5,
        "trackingEnabled": true
      },
      "specifications": {
        "processor": "Intel i7-13700H",
        "memory": "32GB DDR5",
        "storage": "1TB NVMe SSD",
        "graphics": "NVIDIA RTX 4080",
        "display": "15.6\" 144Hz QHD"
      },
      "status": "active",
      "rating": {
        "average": 4.7,
        "count": 156
      },
      "createdAt": "2024-01-10T08:00:00Z",
      "updatedAt": "2024-01-20T14:30:00Z"
    }
  ],
  "pagination": {
    "page": 1,
    "limit": 20,
    "total": 48,
    "totalPages": 3,
    "hasNext": true,
    "hasPrevious": false
  },
  "aggregations": {
    "categories": [
      {
        "id": "cat_electronics_laptops",
        "name": "Laptops",
        "count": 32
      },
      {
        "id": "cat_electronics_desktops",
        "name": "Desktops",
        "count": 16
      }
    ],
    "priceRanges": [
      {
        "min": 500,
        "max": 1000,
        "count": 12
      },
      {
        "min": 1000,
        "max": 2000,
        "count": 28
      }
    ],
    "merchants": [
      {
        "id": "merchant_abc123",
        "name": "TechStore Pro",
        "count": 25
      }
    ]
  }
}
```

---

### POST /api/v1/products
**Summary**: Create a new product (merchant/admin only)

**Authentication**: Bearer Token Required (merchant or admin role)

**Request Body**:
```json
{
  "name": "Wireless Headphones Ultra",
  "description": "Premium wireless headphones with active noise cancellation",
  "price": 299.99,
  "currency": "USD",
  "merchantId": "merchant_xyz789",
  "categoryId": "cat_electronics_audio",
  "tags": ["wireless", "headphones", "noise-cancelling", "bluetooth"],
  "images": [
    "https://api.ecommerce.com/temp/upload_abc123.jpg"
  ],
  "inventory": {
    "quantity": 100,
    "threshold": 10,
    "trackingEnabled": true
  },
  "specifications": {
    "connectivity": "Bluetooth 5.3",
    "batteryLife": "30 hours",
    "chargingTime": "2 hours",
    "weight": "250g"
  },
  "seoData": {
    "metaTitle": "Premium Wireless Headphones - Ultra Sound Quality",
    "metaDescription": "Experience superior sound with our wireless headphones featuring active noise cancellation.",
    "slug": "wireless-headphones-ultra"
  }
}
```

---

### GET /api/v1/products/{productId}
**Summary**: Get product details by ID

**Parameters**:
- `productId` (path, required): Product ID
- `include` (query, optional): `inventory`, `variants`, `merchant`, `category`, `reviews`, `similar`

**Response** includes additional fields when `include=similar`:
```json
{
  "...product_data...",
  "viewCount": 1247,
  "similarProducts": [
    {
      "id": "prod_similar_1",
      "name": "Similar Product 1",
      "price": 279.99
    }
  ]
}
```

---

### PUT /api/v1/products/{productId}
**Summary**: Update product information

**Authentication**: Bearer Token Required (product owner or admin)

---

### DELETE /api/v1/products/{productId}
**Summary**: Delete product

**Authentication**: Bearer Token Required (product owner or admin)

---

### GET /api/v1/products/{productId}/inventory
**Summary**: Get product inventory details

**Authentication**: Bearer Token Required

**Response (200 OK)**:
```json
{
  "quantity": 15,
  "reserved": 3,
  "threshold": 5,
  "trackingEnabled": true,
  "variants": [
    {
      "id": "var_123",
      "sku": "WH-ULTRA-BLK",
      "attributes": {
        "color": "Black",
        "size": "Standard"
      },
      "price": 299.99,
      "quantity": 8
    }
  ]
}
```

---

### PATCH /api/v1/products/{productId}/inventory
**Summary**: Update product inventory

**Authentication**: Bearer Token Required

**Request Body**:
```json
{
  "quantity": 50,
  "operation": "add",
  "reason": "New stock arrival",
  "variants": [
    {
      "variantId": "var_123",
      "quantity": 20,
      "operation": "set"
    }
  ]
}
```

**Operations**:
- `set`: Set absolute quantity
- `add`: Add to current quantity
- `subtract`: Subtract from current quantity

---

## Orders Management

### GET /api/v1/orders
**Summary**: Get orders with advanced filtering and reporting

**Authentication**: Bearer Token Required

**Query Parameters**:
| Parameter | Type | Description |
|-----------|------|-------------|
| `page` | integer | Page number (default: 1) |
| `limit` | integer | Items per page (max: 100, default: 20) |
| `customerId` | string | Filter by customer ID |
| `status` | array | Filter by order status |
| `orderNumber` | string | Search by order number |
| `dateFrom` | datetime | Filter orders from this date |
| `dateTo` | datetime | Filter orders to this date |
| `totalMin` | decimal | Minimum order total |
| `totalMax` | decimal | Maximum order total |
| `paymentMethod` | enum | Filter by payment method |
| `shippingMethod` | enum | Filter by shipping method |
| `country` | string | Filter by shipping country |
| `sortBy` | enum | Sort by: `createdAt`, `updatedAt`, `total`, `orderNumber` |
| `sortOrder` | enum | Sort order: `asc`, `desc` |
| `include` | array | Include: `customer`, `items`, `shipping`, `payments`, `refunds` |

**Example Request**:
```bash
curl -X GET "https://api.ecommerce.com/api/v1/orders?status=processing,shipped&dateFrom=2024-01-01T00:00:00Z&dateTo=2024-01-31T23:59:59Z&include=customer,items&sortBy=createdAt" \
  -H "Authorization: Bearer your_token" \
  -H "Accept: application/json"
```

**Response (200 OK)**:
```json
{
  "data": [
    {
      "id": "ord_987654321",
      "orderNumber": "ORD-2024-001547",
      "customerId": "usr_64f1a2b3c4d5e6f7",
      "status": "processing",
      "items": [
        {
          "productId": "prod_123456789",
          "variantId": "var_123",
          "quantity": 1,
          "unitPrice": 299.99,
          "totalPrice": 299.99,
          "productSnapshot": {
            "name": "Wireless Headphones Ultra",
            "description": "Premium wireless headphones",
            "image": "https://api.ecommerce.com/images/prod_123456789_1.jpg"
          }
        }
      ],
      "totals": {
        "subtotal": 299.99,
        "tax": 24.00,
        "shipping": 9.99,
        "discount": 0.00,
        "total": 333.98,
        "currency": "USD"
      },
      "shippingAddress": {
        "street": "123 Main St",
        "city": "New York",
        "state": "NY",
        "country": "US",
        "postalCode": "10001"
      },
      "paymentMethod": {
        "type": "credit_card",
        "provider": "stripe",
        "last4": "4242"
      },
      "shipping": {
        "method": "standard",
        "cost": 9.99,
        "trackingNumber": "1Z999AA1234567890",
        "carrier": "UPS",
        "estimatedDays": 3
      },
      "createdAt": "2024-01-15T14:30:00Z",
      "updatedAt": "2024-01-16T09:15:00Z"
    }
  ],
  "pagination": {
    "page": 1,
    "limit": 20,
    "total": 156,
    "totalPages": 8,
    "hasNext": true,
    "hasPrevious": false
  },
  "analytics": {
    "totalRevenue": 52147.83,
    "averageOrderValue": 334.28,
    "statusBreakdown": {
      "pending": 12,
      "confirmed": 23,
      "processing": 45,
      "shipped": 67,
      "delivered": 9
    },
    "topProducts": [
      {
        "productId": "prod_123456789",
        "productName": "Gaming Laptop Pro X1",
        "quantity": 23,
        "revenue": 38997.77
      }
    ]
  }
}
```

---

### POST /api/v1/orders
**Summary**: Create a new order

**Authentication**: Bearer Token Required

**Request Body**:
```json
{
  "customerId": "usr_64f1a2b3c4d5e6f7",
  "items": [
    {
      "productId": "prod_123456789",
      "variantId": "var_123",
      "quantity": 1
    },
    {
      "productId": "prod_987654321",
      "quantity": 2
    }
  ],
  "shippingAddress": {
    "street": "123 Main St",
    "city": "New York",
    "state": "NY",
    "country": "US",
    "postalCode": "10001"
  },
  "billingAddress": {
    "street": "123 Main St",
    "city": "New York", 
    "state": "NY",
    "country": "US",
    "postalCode": "10001"
  },
  "paymentMethod": {
    "type": "credit_card",
    "provider": "stripe",
    "token": "tok_visa_4242424242424242"
  },
  "shipping": {
    "method": "express"
  },
  "couponCode": "SAVE10",
  "notes": "Please handle with care",
  "giftMessage": "Happy Birthday!"
}
```

**Response (201 Created)**:
```json
{
  "id": "ord_new123456789",
  "orderNumber": "ORD-2024-001548",
  "status": "pending",
  "totals": {
    "subtotal": 599.97,
    "tax": 48.00,
    "shipping": 19.99,
    "discount": 59.99,
    "total": 607.97,
    "currency": "USD"
  },
  "estimatedDelivery": "2024-01-18T17:00:00Z",
  "createdAt": "2024-01-15T15:45:00Z"
}
```

**Error Responses**:
- **400 Bad Request**: Invalid order data
- **402 Payment Required**: Payment processing failed
- **409 Conflict**: Insufficient inventory

---

### GET /api/v1/orders/{orderId}
**Summary**: Get order details by ID

**Parameters**:
- `orderId` (path, required): Order ID
- `include` (query, optional): `customer`, `items`, `shipping`, `payments`, `refunds`, `tracking`, `history`

**Response** includes order history when `include=history`:
```json
{
  "...order_data...",
  "history": [
    {
      "timestamp": "2024-01-15T15:45:00Z",
      "status": "pending",
      "notes": "Order placed",
      "updatedBy": "customer"
    },
    {
      "timestamp": "2024-01-16T09:15:00Z", 
      "status": "confirmed",
      "notes": "Payment processed successfully",
      "updatedBy": "system"
    },
    {
      "timestamp": "2024-01-16T14:30:00Z",
      "status": "processing",
      "notes": "Order picked and packed",
      "updatedBy": "warehouse_staff"
    }
  ]
}
```

---

### PATCH /api/v1/orders/{orderId}
**Summary**: Update order status or information

**Authentication**: Bearer Token Required (admin/merchant only)

**Request Body**:
```json
{
  "status": "shipped",
  "trackingNumber": "1Z999AA1234567890",
  "carrier": "UPS",
  "estimatedDelivery": "2024-01-19T17:00:00Z",
  "notes": "Package shipped via UPS Ground",
  "notifyCustomer": true
}
```

**Valid Status Transitions**:
- `pending` → `confirmed`, `cancelled`
- `confirmed` → `processing`, `cancelled`
- `processing` → `shipped`, `cancelled`
- `shipped` → `delivered`
- Any status → `cancelled` (with proper authorization)

---

### POST /api/v1/orders/{orderId}/cancel
**Summary**: Cancel an order

**Authentication**: Bearer Token Required

**Request Body**:
```json
{
  "reason": "customer_request",
  "details": "Customer changed mind about purchase",
  "refundAmount": 607.97,
  "restockInventory": true
}
```

**Cancellation Reasons**:
- `customer_request`: Customer requested cancellation
- `out_of_stock`: Product became unavailable
- `payment_failed`: Payment processing failed
- `fraudulent`: Suspected fraudulent order
- `other`: Other reason (details required)

**Response (200 OK)**:
```json
{
  "...order_data...",
  "status": "cancelled",
  "cancellation": {
    "reason": "customer_request",
    "details": "Customer changed mind about purchase",
    "cancelledAt": "2024-01-16T16:00:00Z",
    "refundAmount": 607.97,
    "refundStatus": "processing"
  }
}
```

---

### POST /api/v1/orders/{orderId}/refund
**Summary**: Process order refund

**Authentication**: Bearer Token Required (admin only)

**Request Body**:
```json
{
  "amount": 299.99,
  "reason": "defective_product",
  "items": [
    {
      "productId": "prod_123456789",
      "variantId": "var_123",
      "quantity": 1
    }
  ],
  "notes": "Customer reported headphones not working properly"
}
```

**Refund Reasons**:
- `defective_product`: Product was defective
- `wrong_item`: Wrong item was sent
- `customer_dissatisfaction`: Customer not satisfied
- `return_request`: Customer returned the item
- `other`: Other reason

**Response (200 OK)**:
```json
{
  "refundId": "ref_abc123456789",
  "amount": 299.99,
  "status": "processing",
  "estimatedProcessingTime": "3-5 business days",
  "order": {
    "id": "ord_987654321",
    "status": "refunded"
  }
}
```

## Error Handling

All endpoints return consistent error responses:

### Error Response Format
```json
{
  "error": {
    "code": "VALIDATION_ERROR",
    "message": "Invalid input data",
    "details": {
      "email": "Must be a valid email address",
      "password": "Must contain at least 8 characters with uppercase, lowercase, number, and special character"
    },
    "timestamp": "2024-01-15T15:45:00Z",
    "requestId": "req_abc123456789"
  }
}
```

### Common HTTP Status Codes

| Status Code | Description | When Used |
|-------------|-------------|-----------|
| **200 OK** | Request successful | GET, PUT, PATCH operations |
| **201 Created** | Resource created successfully | POST operations |
| **204 No Content** | Request successful, no content returned | DELETE operations |
| **400 Bad Request** | Invalid request data | Malformed JSON, invalid parameters |
| **401 Unauthorized** | Authentication required or failed | Missing/invalid token |
| **403 Forbidden** | Insufficient permissions | User lacks required role/scope |
| **404 Not Found** | Resource not found | Invalid resource ID |
| **409 Conflict** | Resource conflict | Email already exists, insufficient inventory |
| **422 Unprocessable Entity** | Validation errors | Field validation failures |
| **429 Too Many Requests** | Rate limit exceeded | API rate limiting |
| **500 Internal Server Error** | Server error | Unexpected server errors |

## Rate Limiting

### Rate Limits by Authentication Type

| Authentication | Requests per Minute | Requests per Hour |
|----------------|-------------------|------------------|
| **Anonymous** | 100 | 1,000 |
| **API Key** | 1,000 | 10,000 |
| **JWT (Customer)** | 500 | 5,000 |
| **JWT (Merchant)** | 1,000 | 10,000 |
| **JWT (Admin)** | 2,000 | 20,000 |

### Rate Limit Headers

All responses include rate limiting headers:

```http
X-RateLimit-Limit: 1000
X-RateLimit-Remaining: 987
X-RateLimit-Reset: 1642694400
X-RateLimit-Window: 3600
```

### Rate Limit Exceeded Response (429)

```json
{
  "error": {
    "code": "RATE_LIMIT_EXCEEDED",
    "message": "API rate limit exceeded",
    "details": {
      "limit": 1000,
      "window": "1 hour",
      "retryAfter": 1800
    },
    "timestamp": "2024-01-15T15:45:00Z",
    "requestId": "req_rate_limit_123"
  }
}
```

## Pagination

All list endpoints support pagination with consistent format:

### Pagination Parameters
- `page`: Page number (1-based, default: 1)
- `limit`: Items per page (1-100, default: 20)

### Pagination Response
```json
{
  "pagination": {
    "page": 2,
    "limit": 20,
    "total": 156,
    "totalPages": 8,
    "hasNext": true,
    "hasPrevious": true
  }
}
```

### Pagination Links
Response includes navigation URLs in headers:
```http
Link: <https://api.ecommerce.com/api/v1/users?page=1&limit=20>; rel="first",
      <https://api.ecommerce.com/api/v1/users?page=1&limit=20>; rel="prev",
      <https://api.ecommerce.com/api/v1/users?page=3&limit=20>; rel="next",
      <https://api.ecommerce.com/api/v1/users?page=8&limit=20>; rel="last"
```

## Filtering and Searching

### Search Syntax
- **Simple search**: `search=laptop` (searches name, description, tags)
- **Phrase search**: `search="gaming laptop"` (exact phrase)
- **Multiple terms**: `search=wireless+headphones` (AND operation)

### Filter Parameters
- **Array filters**: `role=customer,merchant` or `role[]=customer&role[]=merchant`
- **Range filters**: `priceMin=100&priceMax=500`
- **Date filters**: `createdAfter=2024-01-01T00:00:00Z`
- **Enum filters**: `status=active`

### Sorting
- **Single field**: `sortBy=createdAt&sortOrder=desc`
- **Multiple fields**: `sort=createdAt:desc,name:asc`

## Data Inclusion

Use the `include` parameter to fetch related data in a single request:

### Examples
```bash
# Include user profile and addresses
GET /api/v1/users/123?include=profile,addresses

# Include product inventory and reviews
GET /api/v1/products/456?include=inventory,reviews

# Include order customer and items
GET /api/v1/orders/789?include=customer,items,shipping
```

### Performance Considerations
- Including related data increases response size
- Use sparingly to avoid performance issues
- Some includes require additional permissions

## Webhooks

### Supported Events
- `user.created` - New user registration
- `user.updated` - User profile changes
- `product.created` - New product added
- `product.updated` - Product information changed
- `product.inventory.low` - Product inventory below threshold
- `order.created` - New order placed
- `order.status.changed` - Order status updated
- `order.shipped` - Order shipped with tracking
- `order.delivered` - Order delivered
- `order.cancelled` - Order cancelled
- `order.refunded` - Refund processed
- `payment.succeeded` - Payment completed
- `payment.failed` - Payment failed

### Webhook Payload Example
```json
{
  "id": "evt_123456789",
  "type": "order.created",
  "created": "2024-01-15T15:45:00Z",
  "data": {
    "object": {
      "id": "ord_987654321",
      "orderNumber": "ORD-2024-001547",
      "customerId": "usr_64f1a2b3c4d5e6f7",
      "status": "pending",
      "total": 333.98,
      "currency": "USD"
    }
  },
  "livemode": true
}
```

## SDK Examples

### JavaScript/Node.js
```javascript
import EcommerceAPI from '@ecommerce/api-client';

const client = new EcommerceAPI({
  apiKey: 'your_api_key',
  baseURL: 'https://api.ecommerce.com/api/v1'
});

// Get products with filtering
const products = await client.products.list({
  search: 'laptop',
  categoryId: ['electronics'],
  priceMin: 500,
  priceMax: 2000,
  sortBy: 'price',
  include: ['inventory', 'reviews']
});

// Create an order
const order = await client.orders.create({
  customerId: 'usr_123',
  items: [
    {
      productId: 'prod_456',
      quantity: 1
    }
  ],
  shippingAddress: {
    street: '123 Main St',
    city: 'New York',
    state: 'NY',
    country: 'US',
    postalCode: '10001'
  },
  paymentMethod: {
    type: 'credit_card',
    token: 'tok_visa_4242'
  }
});
```

### Python
```python
from ecommerce_api import EcommerceClient

client = EcommerceClient(
    api_key='your_api_key',
    base_url='https://api.ecommerce.com/api/v1'
)

# Search products
products = client.products.list(
    search='laptop',
    category_id=['electronics'],
    price_min=500,
    price_max=2000,
    sort_by='price',
    include=['inventory', 'reviews']
)

# Create user
user = client.users.create({
    'email': 'john@example.com',
    'first_name': 'John',
    'last_name': 'Doe',
    'password': 'SecurePass123!',
    'role': 'customer'
})
```

### cURL Examples

#### Create a User
```bash
curl -X POST "https://api.ecommerce.com/api/v1/users" \
  -H "Authorization: Bearer your_token" \
  -H "Content-Type: application/json" \
  -d '{
    "email": "john@example.com",
    "firstName": "John",
    "lastName": "Doe",
    "password": "SecurePass123!",
    "role": "customer"
  }'
```

#### Search Products
```bash
curl -X GET "https://api.ecommerce.com/api/v1/products?search=laptop&categoryId=electronics&priceMin=500&priceMax=2000&sortBy=price&include=inventory" \
  -H "Accept: application/json"
```

#### Create Order
```bash
curl -X POST "https://api.ecommerce.com/api/v1/orders" \
  -H "Authorization: Bearer your_token" \
  -H "Content-Type: application/json" \
  -d '{
    "items": [
      {
        "productId": "prod_123",
        "quantity": 1
      }
    ],
    "shippingAddress": {
      "street": "123 Main St",
      "city": "New York",
      "state": "NY", 
      "country": "US",
      "postalCode": "10001"
    },
    "paymentMethod": {
      "type": "credit_card",
      "token": "tok_visa_4242"
    }
  }'
```

#### Update Order Status
```bash
curl -X PATCH "https://api.ecommerce.com/api/v1/orders/ord_123" \
  -H "Authorization: Bearer your_token" \
  -H "Content-Type: application/json" \
  -d '{
    "status": "shipped",
    "trackingNumber": "1Z999AA1234567890",
    "carrier": "UPS"
  }'
```

## Best Practices

### Authentication
1. **Always use HTTPS** for API requests
2. **Store tokens securely** - never in client-side code
3. **Implement token refresh** for long-running applications
4. **Use appropriate scopes** for different user roles

### Performance
1. **Use pagination** for large datasets
2. **Include only necessary data** with `include` parameter
3. **Implement caching** for frequently accessed data
4. **Use filtering** to reduce response sizes
5. **Monitor rate limits** and implement backoff strategies

### Error Handling
1. **Check HTTP status codes** before processing responses
2. **Parse error details** for user-friendly messages
3. **Implement retry logic** for transient errors
4. **Log request IDs** for debugging support

### Data Management
1. **Validate input data** before sending requests
2. **Handle partial updates** properly with PATCH
3. **Use appropriate data types** for fields
4. **Implement optimistic locking** for concurrent updates

### Security
1. **Validate user permissions** before operations
2. **Sanitize search queries** to prevent injection
3. **Use HTTPS** for all API communications
4. **Implement request signing** for sensitive operations

## Testing

### Test Environment
- **Base URL**: `https://api-staging.ecommerce.com/api/v1`
- **Rate Limits**: 10x higher than production
- **Test Cards**: Use standard test card numbers for payments

### Test Data
The staging environment includes sample data:
- **Test Users**: Various roles and statuses
- **Test Products**: Different categories and price ranges  
- **Test Orders**: Various statuses and scenarios

### Postman Collection
Download our Postman collection for easy API testing:
```
https://api.ecommerce.com/docs/ecommerce-api.postman_collection.json
```

## Support

### Documentation
- **API Reference**: https://docs.ecommerce.com/api
- **Guides**: https://docs.ecommerce.com/guides  
- **SDKs**: https://docs.ecommerce.com/sdks

### Support Channels
- **Email**: api-support@ecommerce.com
- **Developer Slack**: https://ecommerce-dev.slack.com
- **GitHub Issues**: https://github.com/ecommerce/api-issues

### Status Page
Monitor API status and incidents:
- **Status Page**: https://status.ecommerce.com
- **RSS Feed**: https://status.ecommerce.com/rss

---

## Changelog

### Version 1.3.0 (2024-01-22)
- Added advanced product search with aggregations
- Implemented order analytics in list responses
- Added webhook support for real-time notifications
- Enhanced inventory management with batch operations

### Version 1.2.0 (2024-01-10)
- Added user preferences and privacy settings
- Implemented product variants and inventory tracking
- Added order cancellation and refund workflows
- Enhanced error responses with detailed validation

### Version 1.1.0 (2023-12-15)
- Added advanced filtering for all list endpoints
- Implemented data inclusion with `include` parameter
- Added rate limiting with different tiers
- Enhanced pagination with navigation links

### Version 1.0.0 (2023-12-01)
- Initial API release
- Basic CRUD operations for users, products, orders
- JWT authentication
- Standard pagination and sorting